#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#include "app.h"
#include "functions.h"
#include <commctrl.h>
#include <tlhelp32.h>
#include <wchar.h>

static HWND g_launcher_window, g_file_label, g_status_label, g_progress_bar;
static volatile LONG g_stop_requested;
static HANDLE g_roblox_process;

int is_background_test(void) {
    return getenv("ROBLOX_BACKGROUND_TEST") != NULL;
}

void signal_launcher(int closing) {
    static HANDLE handles[2];
    char event_name[64];
    if (!closing) {
        stop_loading_reports();
    }
    const char *id = getenv("ROBLOX_RUN_ID");
    if (!id) {
        return;
    }
    if (!handles[closing]) {
        snprintf(event_name, sizeof event_name, "MacRoblox-%s-%d", id, closing);
        handles[closing] = OpenEventA(EVENT_MODIFY_STATE, FALSE, event_name);
    }
    if (handles[closing]) {
        SetEvent(handles[closing]);
    }
}

static LRESULT CALLBACK launcher_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_CLOSE) {
        g_stop_requested = 1;
        ShowWindow(window, SW_HIDE);
        return 0;
    }
    if (message == WM_CTLCOLORSTATIC) {
        SetBkMode((HDC)wparam, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

void show_file_name(HWND label, const wchar_t *before, const wchar_t *path) {
    enum { LONGEST = 58 };

    wchar_t text[128];
    size_t length = wcslen(path);
    if (length > LONGEST) {
        swprintf(text, 128, L"%ls...%ls", before, path + length - LONGEST);
    } else {
        swprintf(text, 128, L"%ls%ls", length ? before : L"", path);
    }
    SetWindowTextW(label, text);
}

void add_credit_label(HWND window) {
    HWND label = CreateWindowW(L"STATIC", CREDIT_TEXT, WS_CHILD | WS_VISIBLE | SS_NOPREFIX, 20, 88, 405, 18, window, 0,
                               GetModuleHandleW(NULL), 0);
    SendMessageW(label, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}

static DWORD WINAPI launcher_window_thread(LPVOID ready) {
    INITCOMMONCONTROLSEX control_classes = {sizeof control_classes, ICC_PROGRESS_CLASS};
    InitCommonControlsEx(&control_classes);
    HINSTANCE instance = GetModuleHandleW(NULL);
    WNDCLASSW window_class = {.lpfnWndProc = launcher_window_proc,
                              .hInstance = instance,
                              .hCursor = LoadCursorW(0, (LPCWSTR)IDC_ARROW),
                              .hbrBackground = (HBRUSH)(COLOR_WINDOW + 1),
                              .lpszClassName = L"macstarter",
                              .hIcon = LoadIconW(instance, (LPCWSTR)MAKEINTRESOURCEW(1))};
    RegisterClassW(&window_class);
    int w = 460, h = 155;
    g_launcher_window = CreateWindowW(L"macstarter", L"Roblox", WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
                                      (GetSystemMetrics(SM_CXSCREEN) - w) / 2, (GetSystemMetrics(SM_CYSCREEN) - h) / 2,
                                      w, h, 0, 0, instance, 0);
    g_file_label = CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_NOPREFIX, 20, 14, 405, 18,
                                 g_launcher_window, 0, instance, 0);
    g_status_label = CreateWindowW(L"STATIC", L"Starting Roblox...", WS_CHILD | WS_VISIBLE, 20, 38, 405, 18,
                                   g_launcher_window, 0, instance, 0);
    g_progress_bar = CreateWindowW(PROGRESS_CLASSW, L"", WS_CHILD | WS_VISIBLE | PBS_SMOOTH, 20, 64, 405, 16,
                                   g_launcher_window, 0, instance, 0);
    SendMessageW(g_progress_bar, PBM_SETRANGE32, 0, 1000);
    add_credit_label(g_launcher_window);
    SendMessageW(g_file_label, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    SendMessageW(g_status_label, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    ShowWindow(g_launcher_window, is_background_test() ? SW_SHOWNOACTIVATE : SW_SHOW);
    if (!is_background_test()) {
        SetForegroundWindow(g_launcher_window);
    }
    UpdateWindow(g_launcher_window);
    SetEvent((HANDLE)ready);
    for (MSG message; GetMessageW(&message, 0, 0, 0) > 0;) {
        DispatchMessageW(&message);
    }
    return 0;
}

void show_launcher(int visible) {
    if (g_launcher_window) {
        ShowWindowAsync(g_launcher_window, visible ? SW_SHOW : SW_HIDE);
    }
}

void set_status(const wchar_t *text, int progress) {
    if (g_launcher_window) {
        if (text) {
            SetWindowTextW(g_status_label, text);
        }
        PostMessageW(g_progress_bar, PBM_SETPOS, progress, 0);
    }
}

static void show_loading_file(void) {
    static wchar_t shown[512];
    wchar_t file[512];
    read_loading_file(file, 512);
    if (!g_launcher_window || !wcscmp(file, shown)) {
        return;
    }
    wcscpy(shown, file);
    show_file_name(g_file_label, L"Loading ", file);
}

static int find_other_copies(DWORD *pid, int max, int *visible);

typedef struct {
    DWORD *process_ids;
    int count, found;
} WindowSearch;

static BOOL CALLBACK find_visible_window(HWND window, LPARAM lparam) {
    WindowSearch *k = (WindowSearch *)lparam;
    DWORD process_id;
    GetWindowThreadProcessId(window, &process_id);
    if (IsWindowVisible(window) && !GetWindow(window, GW_OWNER)) {
        for (int i = 0; i < k->count; i++) {
            if (k->process_ids[i] == process_id) {
                k->found = 1;
            }
        }
    }
    return TRUE;
}

static int find_other_copies(DWORD *pid, int max, int *visible) {
    wchar_t own_path[MAX_PATH];
    GetModuleFileNameW(NULL, own_path, MAX_PATH);
    const wchar_t *own_name = wcsrchr(own_path, L'\\');
    own_name = own_name ? own_name + 1 : own_path;
    int count = 0;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W entry = {.dwSize = sizeof entry};
    if (snapshot != INVALID_HANDLE_VALUE) {
        for (BOOL ok = Process32FirstW(snapshot, &entry); ok; ok = Process32NextW(snapshot, &entry)) {
            if ((!_wcsicmp(entry.szExeFile, own_name) || !_wcsicmp(entry.szExeFile, L"Roblox (latest).exe") ||
                 !_wcsicmp(entry.szExeFile, L"Roblox Mac.exe")) &&
                entry.th32ProcessID != GetCurrentProcessId() && count < max) {
                pid[count++] = entry.th32ProcessID;
            }
        }
        CloseHandle(snapshot);
    }
    WindowSearch k = {pid, count, 0};
    EnumWindows(find_visible_window, (LPARAM)&k);
    *visible = k.found;
    return count;
}

static int close_other_copies(void) {
    DWORD process_ids[64];
    int has_window, count = find_other_copies(process_ids, 64, &has_window);
    if (!count) {
        return 1;
    }
    static const wchar_t *const buttons[] = {L"Close it and start again", L"Cancel"};
    if (ask_player(
            L"Roblox is already open",
            has_window
                ? L"Close the one that is open and start again?"
                : L"It is still running in the background without a window, so it probably got stuck. Close it and "
                  L"start again?",
            2, buttons)) {
        return 0;
    }
    for (int i = 0; i < count; i++) {
        HANDLE handle = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, process_ids[i]);
        if (handle) {
            TerminateProcess(handle, 1);
            WaitForSingleObject(handle, 5000);
            CloseHandle(handle);
        }
    }
    return 1;
}

static char *collect_problem_details(DWORD code, const char *when) {
    char local_app_data[MAX_PATH], path[MAX_PATH + 40], line[2048], cpu[49] = "";
    size_t capacity = 24000, size = 0;
    char *text = malloc(capacity);
    GetEnvironmentVariableA("LOCALAPPDATA", local_app_data, sizeof local_app_data);
    for (unsigned i = 0; i < 3; i++) {
        unsigned cpuid_words[4];
        __asm__ volatile("cpuid"
                         : "=a"(cpuid_words[0]), "=b"(cpuid_words[1]), "=c"(cpuid_words[2]), "=d"(cpuid_words[3])
                         : "a"(0x80000002u + i), "c"(0));
        memcpy(cpu + i * 16, cpuid_words, 16);
    }
    DISPLAY_DEVICEA display = {.cb = sizeof display};
    EnumDisplayDevicesA(NULL, 0, &display, 0);
    DWORD build = 0, build_size = 64;
    char build_text[64] = "";
    RegGetValueA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", "CurrentBuildNumber",
                 RRF_RT_REG_SZ, NULL, build_text, &build_size);
    build = (DWORD)atoi(build_text);
    size += snprintf(text + size, capacity - size,
                     "Roblox (Mac on Windows) stopped %s, code %#lx\r\nWindows build %lu, %s, %s\r\n", when, code,
                     build, cpu, display.DeviceString);
    snprintf(path, sizeof path, "%s\\MacRoblox\\macload.log", local_app_data);
    FILE *file = fopen(path, "r");
    char last[12][300] = {{0}};
    int k = 0, errs = 0;
    while (file && fgets(line, sizeof line, file)) {
        line[strcspn(line, "\r\n")] = 0;
        int err = strstr(line, "[ERR ") != NULL, is_own_line = !strstr(line, "[mac fd") && !strstr(line, "://");
        if (err && errs++ < 70 && size < capacity - 400) {
            size += snprintf(text + size, capacity - size, "%.300s\r\n", line);
        } else if (is_own_line) {
            snprintf(last[k++ % 12], 300, "%.299s", line);
        }
    }
    if (file) {
        fclose(file);
    } else {
        size += snprintf(text + size, capacity - size, "(no log)\r\n");
    }
    size += snprintf(text + size, capacity - size, "last:\r\n");
    for (int i = 0; i < 12; i++) {
        if (last[(k + i) % 12][0] && size < capacity - 400) {
            size += snprintf(text + size, capacity - size, "%s\r\n", last[(k + i) % 12]);
        }
    }
    snprintf(path, sizeof path, "%s\\MacRoblox\\problem.txt", local_app_data);
    if ((file = fopen(path, "wb"))) {
        fputs(text, file);
        fclose(file);
    }
    return text;
}

static void copy_to_clipboard(const char *text) {
    int count = MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, count * 2);
    MultiByteToWideChar(CP_UTF8, 0, text, -1, GlobalLock(memory), count);
    GlobalUnlock(memory);
    if (OpenClipboard(NULL)) {
        EmptyClipboard();
        SetClipboardData(CF_UNICODETEXT, memory);
        CloseClipboard();
    }
}

static void repair_files(void) {
    char folder[MAX_PATH * 2], backup[MAX_PATH * 2];
    snprintf(folder, sizeof folder, "%s\\version", g_files_dir);
    if (g_is_packed) {
        DeleteFileA(folder);
    }
    snprintf(folder, sizeof folder, "%s\\root\\Users\\player", g_files_dir);
    SYSTEMTIME now;
    GetLocalTime(&now);
    snprintf(backup, sizeof backup, "%s-%04d%02d%02d-%02d%02d%02d", folder, now.wYear, now.wMonth, now.wDay, now.wHour,
             now.wMinute, now.wSecond);
    MoveFileA(folder, backup);
    for (char *text = folder + strlen(g_files_dir) + 1; *text; text++) {
        if (*text == '\\') {
            *text = 0;
            CreateDirectoryA(folder, 0);
            *text = '\\';
        }
    }
    CreateDirectoryA(folder, 0);
    strcat(folder, "\\Library");
    CreateDirectoryA(folder, 0);
}

enum { AGAIN = 1, REPAIR = 2, DONE = 0 };

static int show_problem(DWORD code, int shown) {
    char *text = collect_problem_details(code, shown ? "while running" : "before its window opened");
    if (is_background_test()) {
        free(text);
        return DONE;
    }
    wchar_t name_text[900], *wide_text = NULL;
    const char *why = strstr(text, "FATAL: "), *name = strstr(text, " reason: "), *x = strstr(text, "crashed: ");
    why = why ? why + 7 : name ? name + 9 : x;
    (void)wide_text;
    wchar_t first[300] = L"";
    if (why) {
        int count = MultiByteToWideChar(CP_UTF8, 0, why, (int)strcspn(why, "\r\n"), first, 299);
        first[count > 0 ? count : 0] = 0;
        first[200] = 0;
    }
    swprintf(name_text, 900,
             L"%ls\nCode %#lx\n\nThe details were copied: paste them (Ctrl+V) to whoever helps you with "
             L"this.\n\nRepair sets the files up again and starts with clean settings, so you have to sign in again.",
             first, code);
    copy_to_clipboard(text);
    free(text);
    static const wchar_t *const buttons[] = {L"Try again", L"Repair", L"Close"};
    int answer = ask_player(shown ? L"Roblox stopped" : L"Roblox could not start", name_text, 3, buttons);
    return answer == 0 ? AGAIN : answer == 1 ? REPAIR : DONE;
}

static LONG CALLBACK report_launcher_crash(EXCEPTION_POINTERS *exception) {
    char text[200];
    snprintf(text, sizeof text, "The starter crashed (%#lx at %p). Take a photo of this message.",
             exception->ExceptionRecord->ExceptionCode,
             (void *)((char *)exception->ExceptionRecord->ExceptionAddress - (char *)GetModuleHandleW(NULL)));
    if (!is_background_test()) {
        MessageBoxA(NULL, text, "Roblox could not start", MB_ICONERROR);
    }
    ExitProcess(1);
}

static int run_roblox(void) {
    char id[32], event_name[64];
    static int count;
    snprintf(id, sizeof id, "%lu-%d", GetCurrentProcessId(), ++count);
    wchar_t own_path[MAX_PATH];
    GetModuleFileNameW(NULL, own_path, MAX_PATH);
    HANDLE events[2];
    for (int i = 0; i < 2; i++) {
        snprintf(event_name, sizeof event_name, "MacRoblox-%s-%d", id, i);
        events[i] = CreateEventA(NULL, TRUE, FALSE, event_name);
    }
    SetEnvironmentVariableA("ROBLOX_RUN_ID", id);
    create_loading_status(id);
    char local_app_data[MAX_PATH], log[MAX_PATH + 40];
    GetEnvironmentVariableA("LOCALAPPDATA", local_app_data, sizeof local_app_data);
    snprintf(log, sizeof log, "%s\\MacRoblox\\macload.log", local_app_data);
    DeleteFileA(log);
    STARTUPINFOW startup_info = {.cb = sizeof startup_info};
    PROCESS_INFORMATION process_info;
    HANDLE job = CreateJobObjectW(NULL, NULL);
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION job_limits = {
        .BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE | JOB_OBJECT_LIMIT_SILENT_BREAKAWAY_OK};
    SetInformationJobObject(job, JobObjectExtendedLimitInformation, &job_limits, sizeof job_limits);
    AllowSetForegroundWindow(ASFW_ANY);
    wchar_t command[MAX_PATH + 4];
    swprintf(command, MAX_PATH + 4, L"\"%ls\"", own_path);
    if (!CreateProcessW(own_path, command, NULL, NULL, FALSE, CREATE_SUSPENDED, NULL, NULL, &startup_info,
                        &process_info)) {
        DWORD error = GetLastError();
        CloseHandle(job);
        show_launcher(0);
        return show_problem(0xE0000000 | error, 0);
    }
    AssignProcessToJobObject(job, process_info.hProcess);
    ResumeThread(process_info.hThread);
    CloseHandle(process_info.hThread);
    g_roblox_process = process_info.hProcess;
    ULONGLONG started = GetTickCount64(), ask_again_at = started + 90000;
    int shown = 0, next = DONE;
    DWORD code = 0;
    for (;;) {
        HANDLE handles[2] = {process_info.hProcess, events[0]};
        DWORD waited = WaitForMultipleObjects(shown ? 1 : 2, handles, FALSE, shown ? INFINITE : 30);
        if (waited == WAIT_OBJECT_0) {
            break;
        }
        if (waited == WAIT_OBJECT_0 + 1) {
            shown = 1;
            keep_roblox_update();
            set_status(NULL, 1000);
            show_launcher(0);
            continue;
        }
        show_loading_file();
        ULONGLONG milliseconds = GetTickCount64() - started;
        set_status(milliseconds > 25000 ? L"Still starting. The first time can take a minute..."
                                        : L"Starting Roblox...",
                   (int)(milliseconds * 1000 / (milliseconds + 4000)));
        if (g_stop_requested) {
            TerminateProcess(process_info.hProcess, 0);
            WaitForSingleObject(process_info.hProcess, 5000);
            goto out;
        }
        if (GetTickCount64() > ask_again_at) {
            ask_again_at = GetTickCount64() + 90000;
            if (is_background_test()) {
                continue;
            }
            static const wchar_t *const buttons[] = {L"Keep waiting", L"Stop and show what happened"};
            if (ask_player(L"Roblox is taking very long to start", L"No window has opened yet.", 2, buttons)) {
                TerminateProcess(process_info.hProcess, 0xDEAD);
                WaitForSingleObject(process_info.hProcess, 5000);
                break;
            }
        }
    }
    GetExitCodeProcess(process_info.hProcess, &code);
    show_launcher(0);
    if (code == 1 || code == 3) {
        next = DONE;
    } else if (WaitForSingleObject(events[1], 0) == WAIT_OBJECT_0) {
        next = DONE;
    } else if (!shown && undo_roblox_update()) {
        next = AGAIN;
    } else if (code || !shown) {
        next = show_problem(code, shown);
    }
out:
    if (is_background_test() && code) {
        ExitProcess(code);
    }
    g_roblox_process = NULL;
    CloseHandle(process_info.hProcess);
    CloseHandle(job);
    for (int i = 0; i < 2; i++) {
        CloseHandle(events[i]);
    }
    return next;
}

void start_launcher(void) {
    if (getenv("ROBLOX_RUN_ID")) {
        const char *text = getenv("ROBLOX_TEST_EXIT_CODE");
        if (text) {
            ExitProcess((UINT)atoi(text));
        }
        return;
    }
    SetUnhandledExceptionFilter(report_launcher_crash);
    if (!is_background_test() || getenv("ROBLOX_SHOW_LAUNCHER_IN_TESTS")) {
        HANDLE ready = CreateEventW(0, 1, 0, 0), thread = CreateThread(NULL, 0, launcher_window_thread, ready, 0, NULL);
        if (thread) {
            WaitForSingleObject(ready, 3000);
            CloseHandle(thread);
        }
        if (!is_background_test() && !close_other_copies()) {
            ExitProcess(0);
        }
    }
    int is_retry = 0;
    for (;;) {
        if (!find_mac_files()) {
            show_launcher(0);
            static const wchar_t *const buttons[] = {L"OK"};
            ask_player(L"This copy of Roblox is not complete",
                       L"The Mac files that belong inside the program are missing. The copy was probably "
                       L"interrupted.\n\nCopy \"Roblox Mac.exe\" again (560 MB) and wait until it has finished.",
                       1, buttons);
            ExitProcess(1);
        }
        show_launcher(1);
        if (!is_retry) {
            start_graphics_check();
            update_roblox();
            if (!prepare_graphics()) {
                ExitProcess(0);
            }
        }
        set_status(L"Starting Roblox...", 0);
        int next = run_roblox();
        if (next == DONE) {
            ExitProcess(0);
        }
        if (next == REPAIR) {
            show_launcher(1);
            set_status(L"Repairing...", 0);
            repair_files();
        }
        is_retry = next != REPAIR;
        g_stop_requested = 0;
    }
}
