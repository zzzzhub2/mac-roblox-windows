#include "app.h"
#include "functions.h"
#include <winhttp.h>

#define VERSION_HOST L"clientsettingscdn.roblox.com"
#define VERSION_PATH L"/v2/client-version/MacPlayer"
#define DOWNLOAD_HOST L"setup.rbxcdn.com"
#define SPACE_NEEDED (900ull << 20)

typedef struct {
    char number[64];
    char upload[64];
} RobloxVersion;

static char g_new_upload[64];

static void get_app_path(char *path, const char *inside) {
    snprintf(path, MAX_PATH, "%s\\Applications\\Roblox.app%s", g_mac_root, inside);
}

static void get_update_path(char *path, const char *name) {
    snprintf(path, MAX_PATH, "%s\\update\\%s", g_files_dir, name);
}

static int read_text_file(const char *path, char *text, size_t size) {
    FILE *file = fopen(path, "rb");
    if (!file) {
        return 0;
    }
    size_t length = fread(text, 1, size - 1, file);
    fclose(file);
    text[length] = 0;
    return 1;
}

static int read_app_version(const char *plist_path, char *version, size_t size) {
    char text[16384];
    if (!read_text_file(plist_path, text, sizeof text)) {
        return 0;
    }
    char *key = strstr(text, "<key>CFBundleShortVersionString</key>");
    char *start = key ? strstr(key, "<string>") : NULL;
    char *end = start ? strstr(start, "</string>") : NULL;
    if (!end) {
        return 0;
    }
    start += strlen("<string>");
    snprintf(version, size, "%.*s", (int)(end - start), start);
    return 1;
}

int read_roblox_version(char *version, size_t size) {
    char path[MAX_PATH];
    get_app_path(path, "\\Contents\\Info.plist");
    return read_app_version(path, version, size);
}

static int read_json_value(const char *json, const char *key, char *value, size_t size) {
    char pattern[64];
    snprintf(pattern, sizeof pattern, "\"%s\":\"", key);
    const char *start = strstr(json, pattern);
    if (!start) {
        return 0;
    }
    start += strlen(pattern);
    size_t length = strspn(start, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-");
    if (!length || length >= size || start[length] != '"') {
        return 0;
    }
    memcpy(value, start, length);
    value[length] = 0;
    return 1;
}

typedef struct {
    HINTERNET session, connection, request;
    uint64_t size;
} Download;

static void close_download(Download *download) {
    if (download->request) {
        WinHttpCloseHandle(download->request);
    }
    if (download->connection) {
        WinHttpCloseHandle(download->connection);
    }
    if (download->session) {
        WinHttpCloseHandle(download->session);
    }
    memset(download, 0, sizeof *download);
}

static int open_download(Download *download, const wchar_t *host, const wchar_t *path) {
    memset(download, 0, sizeof *download);
    download->session = WinHttpOpen(L"MacRoblox", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, NULL, NULL, 0);
    if (!download->session) {
        return 0;
    }
    WinHttpSetTimeouts(download->session, 3000, 3000, 5000, 10000);
    download->connection = WinHttpConnect(download->session, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (download->connection) {
        download->request =
            WinHttpOpenRequest(download->connection, L"GET", path, NULL, NULL, NULL, WINHTTP_FLAG_SECURE);
    }
    DWORD status = 0, status_size = sizeof status;
    if (!download->request || !WinHttpSendRequest(download->request, NULL, 0, NULL, 0, 0, 0) ||
        !WinHttpReceiveResponse(download->request, NULL) ||
        !WinHttpQueryHeaders(download->request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, NULL, &status,
                             &status_size, NULL) ||
        status != 200) {
        close_download(download);
        return 0;
    }
    wchar_t length[32];
    DWORD length_size = sizeof length;
    if (WinHttpQueryHeaders(download->request, WINHTTP_QUERY_CONTENT_LENGTH, NULL, length, &length_size, NULL)) {
        download->size = _wcstoui64(length, NULL, 10);
    }
    return 1;
}

static int fetch_latest_version(RobloxVersion *latest) {
    Download download;
    char json[2048];
    DWORD length = 0, bytes_read = 0;
    if (!open_download(&download, VERSION_HOST, VERSION_PATH)) {
        return 0;
    }
    while (length < sizeof json - 1 &&
           WinHttpReadData(download.request, json + length, (DWORD)sizeof json - 1 - length, &bytes_read) &&
           bytes_read) {
        length += bytes_read;
    }
    json[length] = 0;
    close_download(&download);
    return read_json_value(json, "version", latest->number, sizeof latest->number) &&
           read_json_value(json, "clientVersionUpload", latest->upload, sizeof latest->upload);
}

static int download_roblox(const RobloxVersion *version, const char *zip_path) {
    Download download;
    wchar_t url_path[160], status[160];
    swprintf(url_path, 160, L"/mac/%hs-RobloxPlayer.zip", version->upload);
    if (!open_download(&download, DOWNLOAD_HOST, url_path)) {
        return 0;
    }
    FILE *file = fopen(zip_path, "wb");
    uint8_t *buffer = malloc(1 << 20);
    uint64_t received = 0;
    DWORD bytes_read = 0;
    int is_good = file && buffer;
    while (is_good && (is_good = WinHttpReadData(download.request, buffer, 1 << 20, &bytes_read)) && bytes_read) {
        is_good = fwrite(buffer, 1, bytes_read, file) == bytes_read;
        received += bytes_read;
        int progress = download.size ? (int)(received * 800 / download.size) : 0;
        swprintf(status, 160, L"Updating Roblox to %hs: %llu of %llu MB", version->number, received >> 20,
                 download.size >> 20);
        set_status(status, progress);
    }
    if (file && fclose(file)) {
        is_good = 0;
    }
    free(buffer);
    uint64_t expected = download.size;
    close_download(&download);
    return is_good && received && (!expected || received == expected);
}

static int run_and_wait(const char *command, const char *folder) {
    char line[MAX_PATH * 3];
    snprintf(line, sizeof line, "%s", command);
    STARTUPINFOA startup_info = {.cb = sizeof startup_info};
    PROCESS_INFORMATION process_info;
    DWORD code = 1;
    if (!CreateProcessA(NULL, line, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, folder, &startup_info, &process_info)) {
        return 0;
    }
    WaitForSingleObject(process_info.hProcess, 600000);
    GetExitCodeProcess(process_info.hProcess, &code);
    CloseHandle(process_info.hProcess);
    CloseHandle(process_info.hThread);
    return code == 0;
}

static int is_mac_program(const char *path) {
    uint32_t header[2] = {0};
    FILE *file = fopen(path, "rb");
    if (!file) {
        return 0;
    }
    size_t count = fread(header, sizeof header[0], 2, file);
    fclose(file);
    return count == 2 && header[0] == MH_MAGIC_64 && header[1] == 0x01000007;
}

static int extract_roblox(const RobloxVersion *version, const char *zip_path) {
    char folder[MAX_PATH], windows[MAX_PATH], command[MAX_PATH * 3], path[MAX_PATH], number[64];
    get_update_path(folder, "");
    folder[strlen(folder) - 1] = 0;
    GetWindowsDirectoryA(windows, sizeof windows);
    snprintf(command, sizeof command, "\"%s\\System32\\tar.exe\" -xf \"%s\"", windows, zip_path);
    if (!run_and_wait(command, folder)) {
        return 0;
    }
    get_update_path(path, "RobloxPlayer.app\\Contents\\MacOS\\RobloxPlayer");
    if (!is_mac_program(path)) {
        return 0;
    }
    get_update_path(path, "RobloxPlayer.app\\Contents\\Info.plist");
    if (!read_app_version(path, number, sizeof number) || strcmp(number, version->number)) {
        return 0;
    }

    get_update_path(path, "RobloxPlayer.app\\Contents\\MacOS\\RobloxPlayerInstaller.app");
    delete_folder(path);
    get_update_path(path, "RobloxPlayer.app\\Contents\\Resources\\shaders\\shaders_metal_osx.pack");
    DeleteFileA(path);
    get_update_path(path, "RobloxPlayer.app");
    snprintf(command, sizeof command, "\"%s\\System32\\compact.exe\" /c /i /q /s /exe:xpress16k", windows);
    run_and_wait(command, path);
    return 1;
}

static int put_in_place(void) {
    char app[MAX_PATH], previous[MAX_PATH], fresh[MAX_PATH];
    get_app_path(app, "");
    get_app_path(previous, ".previous");
    get_update_path(fresh, "RobloxPlayer.app");
    delete_folder(previous);
    int had_one = file_exists(app);
    if (had_one && !MoveFileA(app, previous)) {
        return 0;
    }
    if (!MoveFileA(fresh, app)) {
        if (had_one) {
            MoveFileA(previous, app);
        }
        return 0;
    }
    return 1;
}

static int has_free_space(void) {
    ULARGE_INTEGER available;
    return !GetDiskFreeSpaceExA(g_files_dir, &available, NULL, NULL) || available.QuadPart > SPACE_NEEDED;
}

static int is_skipped(const RobloxVersion *version) {
    char path[MAX_PATH], text[64];
    snprintf(path, sizeof path, "%s\\skipped_version.txt", g_files_dir);
    return read_text_file(path, text, sizeof text) && !strcmp(text, version->upload);
}

void update_roblox(void) {
    char installed[64] = "none", folder[MAX_PATH], zip_path[MAX_PATH];
    RobloxVersion latest;
    g_new_upload[0] = 0;
    if (getenv("ROBLOX_NO_UPDATE") || (is_background_test() && !getenv("ROBLOX_UPDATE_IN_TESTS"))) {
        return;
    }
    set_status(L"Looking for a new version of Roblox...", 0);
    read_roblox_version(installed, sizeof installed);
    if (!fetch_latest_version(&latest) || !strcmp(installed, latest.number) || is_skipped(&latest) ||
        !has_free_space()) {
        return;
    }
    get_update_path(folder, "");
    folder[strlen(folder) - 1] = 0;
    delete_folder(folder);
    CreateDirectoryA(folder, NULL);
    get_update_path(zip_path, "RobloxPlayer.zip");
    int is_ready = download_roblox(&latest, zip_path);
    if (is_ready) {
        set_status(L"Unpacking the new version...", 850);
        is_ready = extract_roblox(&latest, zip_path) && put_in_place();
    }
    if (is_ready) {
        strcpy(g_new_upload, latest.upload);
    }
    delete_folder(folder);
}

int undo_roblox_update(void) {
    char app[MAX_PATH], previous[MAX_PATH], failed[MAX_PATH], path[MAX_PATH];
    if (!g_new_upload[0]) {
        return 0;
    }
    get_app_path(app, "");
    get_app_path(previous, ".previous");
    get_app_path(failed, ".failed");
    if (!file_exists(previous) || !MoveFileA(app, failed)) {
        return 0;
    }
    if (!MoveFileA(previous, app)) {
        MoveFileA(failed, app);
        return 0;
    }
    delete_folder(failed);
    snprintf(path, sizeof path, "%s\\skipped_version.txt", g_files_dir);
    FILE *file = fopen(path, "wb");
    if (file) {
        fputs(g_new_upload, file);
        fclose(file);
    }
    g_new_upload[0] = 0;
    return 1;
}

void keep_roblox_update(void) {
    char previous[MAX_PATH];
    get_app_path(previous, ".previous");
    delete_folder(previous);
    g_new_upload[0] = 0;
}
