#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#include "app.h"
#include "functions.h"
#include <commctrl.h>
#include <compressapi.h>
#include <winioctl.h>

#define SPARE_SPACE (300ull << 20)
#define SPARSE_FILE_SIZE (64u << 20)
#define MAX_UNPACK_WORKERS 5
#define SETUP_WAIT_MS 300000

#pragma pack(push, 1)

typedef struct {
    char magic[8];
    uint64_t index_offset;
    uint32_t index_packed_size, index_size, chunks, files;
    uint64_t bytes, version;
} PackTrailer;

typedef struct {
    uint64_t offset;
    uint32_t packed_size, raw_size;
} PackChunk;

typedef struct {
    uint64_t file_offset;
    uint32_t chunk, chunk_offset, length;
} FilePiece;

#pragma pack(pop)

typedef struct {
    uint32_t file;
    FilePiece piece;
} UnpackJob;

typedef struct {
    uint32_t piece_count;
    uint16_t name_length;
    uint64_t size;
    const uint8_t *name;
    const uint8_t *pieces;
} FileRecord;

static const uint8_t *g_packed_data;
static PackChunk *g_chunks;
static UnpackJob *g_jobs;
static uint32_t *g_first_job;
static wchar_t **g_file_paths;
static HANDLE *g_file_handles;
static SRWLOCK *g_file_locks;
static PackTrailer g_trailer;
static volatile LONG g_next_chunk, g_failure;
static volatile LONG64 g_bytes_written;
static wchar_t g_target_folder[MAX_PATH];
static HWND g_setup_window, g_progress_bar, g_status_text, g_file_text;
static const wchar_t *volatile g_current_file;
static volatile LONG g_is_compressing, g_is_finished;

static int decompress_chunk(const void *source, size_t size, void *destination, size_t length) {
    DECOMPRESSOR_HANDLE decompressor;
    SIZE_T unpacked_size = 0;
    if (!CreateDecompressor(COMPRESS_ALGORITHM_LZMS, NULL, &decompressor)) {
        return 0;
    }
    BOOL ok = Decompress(decompressor, source, size, destination, length, &unpacked_size);
    CloseDecompressor(decompressor);
    return ok && unpacked_size == length;
}

static void make_folders(wchar_t *wide_text) {
    for (wchar_t *cursor = wide_text + (wcsncmp(wide_text, L"\\\\?\\", 4) ? 3 : 7); *cursor; cursor++) {
        if (*cursor == L'\\') {
            *cursor = 0;
            CreateDirectoryW(wide_text, NULL);
            *cursor = L'\\';
        }
    }
}

static DWORD WINAPI unpack_worker(LPVOID context) {
    (void)context;
    for (;;) {
        LONG index = InterlockedIncrement(&g_next_chunk) - 1;
        if (index >= (LONG)g_trailer.chunks || g_failure) {
            return 0;
        }
        uint8_t *raw_bytes = malloc(g_chunks[index].raw_size);
        if (!raw_bytes || !decompress_chunk(g_packed_data + g_chunks[index].offset, g_chunks[index].packed_size,
                                            raw_bytes, g_chunks[index].raw_size)) {
            g_failure = 1;
            free(raw_bytes);
            return 0;
        }
        for (uint32_t j = g_first_job[index]; j < g_first_job[index + 1]; j++) {
            UnpackJob *job = &g_jobs[j];
            g_current_file = g_file_paths[job->file];
            OVERLAPPED overlapped = {0};
            DWORD bytes_written = 0;
            overlapped.Offset = (DWORD)job->piece.file_offset;
            overlapped.OffsetHigh = (DWORD)(job->piece.file_offset >> 32);
            AcquireSRWLockExclusive(&g_file_locks[job->file]);
            if (!g_file_handles[job->file]) {
                g_file_handles[job->file] =
                    CreateFileW(g_file_paths[job->file], GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                OPEN_EXISTING, 0, NULL);
            }
            ReleaseSRWLockExclusive(&g_file_locks[job->file]);
            if (g_file_handles[job->file] == INVALID_HANDLE_VALUE ||
                !WriteFile(g_file_handles[job->file], raw_bytes + job->piece.chunk_offset, job->piece.length,
                           &bytes_written, &overlapped) ||
                bytes_written != job->piece.length) {
                g_failure = 2;
                break;
            }
            InterlockedExchangeAdd64(&g_bytes_written, bytes_written);
        }
        free(raw_bytes);
    }
}

static LRESULT CALLBACK setup_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_CLOSE) {
        if (MessageBoxW(window, L"Stop setting up Roblox?", L"Roblox", MB_YESNO | MB_ICONQUESTION) == IDYES) {
            ExitProcess(1);
        }
        return 0;
    }
    if (message == WM_TIMER) {
        if (g_is_finished) {
            KillTimer(window, 1);
            DestroyWindow(window);
            return 0;
        }
        int percent = g_is_compressing  ? 100
                      : g_trailer.bytes ? (int)(g_bytes_written * 100 / (LONG64)g_trailer.bytes)
                                        : 0;
        wchar_t text[200];
        SendMessageW(g_progress_bar, PBM_SETPOS, percent, 0);
        swprintf(text, 200,
                 g_is_compressing ? L"Almost done: making the files smaller..."
                                  : L"Setting up Roblox. This happens only once. %d%%",
                 percent);
        SetWindowTextW(g_status_text, text);
        const wchar_t *file = g_is_compressing ? NULL : g_current_file;
        size_t folder_length = wcslen(L"\\\\?\\") + wcslen(g_target_folder) + 1;
        show_file_name(g_file_text, L"Unpacking ", file && wcslen(file) > folder_length ? file + folder_length : L"");
        return 0;
    }
    if (message == WM_CTLCOLORSTATIC) {
        SetBkMode((HDC)wparam, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    }
    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

static DWORD WINAPI setup_window_thread(LPVOID context) {
    (void)context;
    show_launcher(0);
    INITCOMMONCONTROLSEX control_classes = {sizeof control_classes, ICC_PROGRESS_CLASS};
    InitCommonControlsEx(&control_classes);
    HINSTANCE instance = GetModuleHandleW(NULL);
    WNDCLASSW window_class = {.lpfnWndProc = setup_window_proc,
                              .hInstance = instance,
                              .hCursor = LoadCursorW(0, (LPCWSTR)IDC_ARROW),
                              .hbrBackground = (HBRUSH)(COLOR_WINDOW + 1),
                              .lpszClassName = L"macsetup",
                              .hIcon = LoadIconW(instance, (LPCWSTR)MAKEINTRESOURCEW(1))};
    RegisterClassW(&window_class);
    int w = 460, h = 155;
    g_setup_window = CreateWindowW(L"macsetup", L"Roblox", WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
                                   (GetSystemMetrics(SM_CXSCREEN) - w) / 2, (GetSystemMetrics(SM_CYSCREEN) - h) / 2, w,
                                   h, 0, 0, instance, 0);
    g_status_text =
        CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE, 20, 38, 405, 18, g_setup_window, 0, instance, 0);
    g_progress_bar =
        CreateWindowW(PROGRESS_CLASSW, L"", WS_CHILD | WS_VISIBLE, 20, 64, 405, 16, g_setup_window, 0, instance, 0);
    g_file_text = CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_NOPREFIX, 20, 14, 405, 18, g_setup_window, 0,
                                instance, 0);
    SendMessageW(g_file_text, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    SendMessageW(g_status_text, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    add_credit_label(g_setup_window);
    SetTimer(g_setup_window, 1, 100, NULL);
    SendMessageW(g_setup_window, WM_TIMER, 1, 0);
    ShowWindow(g_setup_window, SW_SHOW);
    for (MSG message; GetMessageW(&message, 0, 0, 0) > 0;) {
        DispatchMessageW(&message);
    }
    return 0;
}

static void run_hidden(wchar_t *command, const wchar_t *cwd) {
    STARTUPINFOW startup_info = {.cb = sizeof startup_info};
    PROCESS_INFORMATION process_info;
    if (CreateProcessW(NULL, command, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, cwd, &startup_info, &process_info)) {
        WaitForSingleObject(process_info.hProcess, 600000);
        CloseHandle(process_info.hProcess);
        CloseHandle(process_info.hThread);
    }
}

static void setup_failed(const char *why) {
    MessageBoxA(g_setup_window, why, "Roblox could not be set up", MB_ICONERROR);
    ExitProcess(1);
}

static int read_trailer(HANDLE program_file) {
    LARGE_INTEGER file_size;
    DWORD bytes_read;
    if (!GetFileSizeEx(program_file, &file_size)) {
        return 0;
    }
    LARGE_INTEGER position = {.QuadPart = file_size.QuadPart - (LONGLONG)sizeof g_trailer};
    SetFilePointerEx(program_file, position, NULL, FILE_BEGIN);
    return ReadFile(program_file, &g_trailer, sizeof g_trailer, &bytes_read, NULL) && bytes_read == sizeof g_trailer &&
           !memcmp(g_trailer.magic, "MACPACK1", 8);
}

static void choose_target_folder(void) {
    wchar_t local_app_data[MAX_PATH];
    if (!GetEnvironmentVariableW(L"ROBLOX_FILES_FOLDER", g_target_folder, MAX_PATH)) {
        GetEnvironmentVariableW(L"LOCALAPPDATA", local_app_data, MAX_PATH);
        swprintf(g_target_folder, MAX_PATH, L"%ls\\MacRoblox\\files", local_app_data);
    }
}

static void get_target_path(wchar_t *path, const wchar_t *name) {
    swprintf(path, MAX_PATH, L"%ls\\%ls", g_target_folder, name);
}

static uint64_t read_unpacked_version(void) {
    wchar_t path[MAX_PATH];
    uint64_t version = 0;
    DWORD bytes_read;
    get_target_path(path, L"version");
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (file == INVALID_HANDLE_VALUE) {
        return 0;
    }
    if (!ReadFile(file, &version, sizeof version, &bytes_read, NULL) || bytes_read != sizeof version) {
        version = 0;
    }
    CloseHandle(file);
    return version;
}

static void write_unpacked_version(void) {
    wchar_t path[MAX_PATH];
    DWORD bytes_written;
    get_target_path(path, L"version");
    HANDLE file = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    WriteFile(file, &g_trailer.version, sizeof g_trailer.version, &bytes_written, NULL);
    CloseHandle(file);
}

static void check_free_space(void) {
    ULARGE_INTEGER available;
    uint64_t needed = g_trailer.bytes + SPARE_SPACE;
    if (GetDiskFreeSpaceExW(g_target_folder, &available, NULL, NULL) && available.QuadPart < needed) {
        char text[200];
        snprintf(text, sizeof text,
                 "Roblox needs %.1f GB of free space to set itself up. It uses about 900 MB afterwards.", needed / 1e9);
        setup_failed(text);
    }
}

static wchar_t *make_target_file_path(const uint8_t *name, int name_length) {
    wchar_t relative_path[MAX_PATH * 2];
    int length = MultiByteToWideChar(CP_UTF8, 0, (const char *)name, name_length, relative_path, MAX_PATH * 2 - 1);
    relative_path[length] = 0;
    for (wchar_t *character = relative_path; *character; character++) {
        if (*character == L'/') {
            *character = L'\\';
        }
    }
    size_t capacity = wcslen(g_target_folder) + length + 8;
    wchar_t *path = malloc(capacity * sizeof *path);
    swprintf(path, capacity, L"\\\\?\\%ls\\%ls", g_target_folder, relative_path);
    return path;
}

static void create_empty_file(wchar_t *path, uint64_t size) {
    static wchar_t last_folder[MAX_PATH * 4];
    size_t folder_length = wcsrchr(path, L'\\') - path + 1;
    if (wcsncmp(last_folder, path, folder_length) || last_folder[folder_length]) {
        make_folders(path);
        wcsncpy(last_folder, path, folder_length);
        last_folder[folder_length] = 0;
    }
    DeleteFileW(path);
    HANDLE file = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    if (file == INVALID_HANDLE_VALUE) {
        setup_failed("A file could not be written. Is Roblox already running?");
    }
    if (size > SPARSE_FILE_SIZE) {
        DWORD returned;
        DeviceIoControl(file, FSCTL_SET_SPARSE, NULL, 0, NULL, 0, &returned, NULL);
    }
    LARGE_INTEGER end = {.QuadPart = (LONGLONG)size};
    SetFilePointerEx(file, end, NULL, FILE_BEGIN);
    SetEndOfFile(file);
    CloseHandle(file);
}

static const uint8_t *read_file_record(const uint8_t *cursor, FileRecord *record) {
    memcpy(&record->piece_count, cursor, 4);
    memcpy(&record->size, cursor + 4, 8);
    memcpy(&record->name_length, cursor + 12, 2);
    record->name = cursor + 14;
    record->pieces = record->name + record->name_length;
    return record->pieces + record->piece_count * sizeof(FilePiece);
}

static FilePiece get_piece(const FileRecord *record, uint32_t index) {
    FilePiece piece;
    memcpy(&piece, record->pieces + index * sizeof piece, sizeof piece);
    return piece;
}

static uint32_t create_files_and_count_jobs(const uint8_t *records) {
    uint32_t job_count = 0;
    FileRecord record;
    for (uint32_t i = 0; i < g_trailer.files; i++) {
        records = read_file_record(records, &record);
        g_file_paths[i] = make_target_file_path(record.name, record.name_length);
        create_empty_file(g_file_paths[i], record.size);
        for (uint32_t k = 0; k < record.piece_count; k++) {
            g_first_job[get_piece(&record, k).chunk + 2]++;
            job_count++;
        }
    }
    return job_count;
}

static void sort_jobs_by_chunk(const uint8_t *records) {
    FileRecord record;
    for (uint32_t i = 2; i < g_trailer.chunks + 2; i++) {
        g_first_job[i] += g_first_job[i - 1];
    }
    for (uint32_t i = 0; i < g_trailer.files; i++) {
        records = read_file_record(records, &record);
        for (uint32_t k = 0; k < record.piece_count; k++) {
            FilePiece piece = get_piece(&record, k);
            UnpackJob *job = &g_jobs[g_first_job[piece.chunk + 1]++];
            job->file = i;
            job->piece = piece;
        }
    }
}

static void prepare_jobs(uint8_t *index_data) {
    const uint8_t *records = index_data + g_trailer.chunks * sizeof(PackChunk);
    g_chunks = (PackChunk *)index_data;
    g_file_paths = calloc(g_trailer.files, sizeof *g_file_paths);
    g_file_handles = calloc(g_trailer.files, sizeof *g_file_handles);
    g_file_locks = calloc(g_trailer.files, sizeof *g_file_locks);
    g_first_job = calloc(g_trailer.chunks + 2, sizeof *g_first_job);
    uint32_t job_count = create_files_and_count_jobs(records);
    g_jobs = malloc((job_count + 1) * sizeof *g_jobs);
    sort_jobs_by_chunk(records);
}

static void run_unpack_workers(void) {
    SYSTEM_INFO system_info;
    HANDLE threads[MAX_UNPACK_WORKERS];
    GetSystemInfo(&system_info);
    int thread_count = system_info.dwNumberOfProcessors > MAX_UNPACK_WORKERS ? MAX_UNPACK_WORKERS
                                                                             : (int)system_info.dwNumberOfProcessors;
    for (int i = 0; i < thread_count; i++) {
        threads[i] = CreateThread(NULL, 0, unpack_worker, NULL, 0, NULL);
    }
    WaitForMultipleObjects(thread_count, threads, TRUE, INFINITE);
    for (int i = 0; i < thread_count; i++) {
        CloseHandle(threads[i]);
    }
    for (uint32_t i = 0; i < g_trailer.files; i++) {
        if (g_file_handles[i] && g_file_handles[i] != INVALID_HANDLE_VALUE) {
            CloseHandle(g_file_handles[i]);
        }
    }
    if (g_failure) {
        setup_failed(g_failure == 1 ? "The program file is damaged. Copy it again."
                                    : "A file could not be written. The disk may be full.");
    }
}

static void compress_files_on_disk(void) {
    static const wchar_t *const folders[] = {L"dyld-mini", L"root\\Applications", L"root\\System", L"root\\usr"};
    wchar_t path[MAX_PATH];
    g_is_compressing = 1;
    for (size_t i = 0; i < sizeof folders / sizeof *folders; i++) {
        wchar_t command[] = L"compact.exe /c /i /q /s /exe:lzx";
        get_target_path(path, folders[i]);
        run_hidden(command, path);
    }
}

static void create_player_folders(void) {
    static const wchar_t *const folders[] = {L"root\\tmp\\", L"root\\Users\\player\\Library\\",
                                             L"root\\Library\\Caches\\"};
    wchar_t path[MAX_PATH];
    for (size_t i = 0; i < sizeof folders / sizeof *folders; i++) {
        get_target_path(path, folders[i]);
        make_folders(path);
    }
}

static void unpack_files(HANDLE program_file) {
    wchar_t path[MAX_PATH];
    get_target_path(path, L"");
    make_folders(path);
    check_free_space();
    HANDLE section = CreateFileMappingW(program_file, NULL, PAGE_READONLY, 0, 0, NULL);
    g_packed_data = section ? MapViewOfFile(section, FILE_MAP_READ, 0, 0, 0) : NULL;
    if (!g_packed_data) {
        setup_failed("The program file could not be read.");
    }
    uint8_t *index_data = malloc(g_trailer.index_size);
    if (!index_data || !decompress_chunk(g_packed_data + g_trailer.index_offset, g_trailer.index_packed_size,
                                         index_data, g_trailer.index_size)) {
        setup_failed("The program file is damaged. Copy it again.");
    }
    HANDLE window_thread = CreateThread(NULL, 0, setup_window_thread, NULL, 0, NULL);
    get_target_path(path, L"version");
    DeleteFileW(path);
    prepare_jobs(index_data);
    run_unpack_workers();
    compress_files_on_disk();
    create_player_folders();
    write_unpacked_version();
    g_is_finished = 1;
    WaitForSingleObject(window_thread, 2000);
    CloseHandle(window_thread);
    UnmapViewOfFile(g_packed_data);
    CloseHandle(section);
    free(index_data);
}

static HANDLE wait_for_setup_turn(void) {
    HANDLE mutex = CreateMutexW(NULL, FALSE, L"MacRobloxSetup");
    if (WaitForSingleObject(mutex, SETUP_WAIT_MS) == WAIT_TIMEOUT) {
        setup_failed("Another copy of Roblox is still setting up, or got stuck. Restart this PC and try again.");
    }
    return mutex;
}

int open_packed_files(char *folder, size_t size) {
    wchar_t own_path[MAX_PATH];
    GetModuleFileNameW(NULL, own_path, MAX_PATH);
    HANDLE program_file = CreateFileW(own_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (program_file == INVALID_HANDLE_VALUE) {
        return 0;
    }
    if (!read_trailer(program_file)) {
        CloseHandle(program_file);
        return 0;
    }
    choose_target_folder();
    WideCharToMultiByte(CP_ACP, 0, g_target_folder, -1, folder, (int)size, NULL, NULL);
    if (read_unpacked_version() != g_trailer.version) {
        HANDLE mutex = wait_for_setup_turn();
        if (read_unpacked_version() != g_trailer.version) {
            unpack_files(program_file);
        }
        ReleaseMutex(mutex);
        CloseHandle(mutex);
    }
    CloseHandle(program_file);
    return 1;
}
