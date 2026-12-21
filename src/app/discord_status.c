#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winhttp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

extern char g_mac_root[MAX_PATH];
static char g_response[65536], g_line[65536], g_frame[65536];
static FILETIME g_started;

static int fetch_web_text(const wchar_t *host, const wchar_t *path) {
    HINTERNET session = WinHttpOpen(L"MacPlayerPresence/1", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, NULL, NULL, 0);
    if (!session) {
        return 0;
    }
    WinHttpSetTimeouts(session, 3000, 3000, 3000, 4000);
    HINTERNET connection = WinHttpConnect(session, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET request =
        connection ? WinHttpOpenRequest(connection, L"GET", path, NULL, NULL, NULL, WINHTTP_FLAG_SECURE) : NULL;
    DWORD status = 0, size = sizeof status, length = 0, bytes_read;
    int ok = 0;
    if (request && WinHttpSendRequest(request, NULL, 0, NULL, 0, 0, 0) && WinHttpReceiveResponse(request, NULL) &&
        WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, NULL, &status, &size,
                            NULL) &&
        status == 200) {
        while (length < sizeof g_response - 1 &&
               WinHttpReadData(request, g_response + length, sizeof g_response - 1 - length, &bytes_read)) {
            if (!bytes_read) {
                g_response[length] = 0;
                ok = 1;
                break;
            }
            length += bytes_read;
        }
    }
    if (request) {
        WinHttpCloseHandle(request);
    }
    if (connection) {
        WinHttpCloseHandle(connection);
    }
    WinHttpCloseHandle(session);
    return ok;
}

static int find_game_name(unsigned long long place, char *name) {
    wchar_t url[160];
    swprintf(url, 160, L"/universes/v1/places/%llu/universe", place);
    if (!fetch_web_text(L"apis.roblox.com", url)) {
        return 0;
    }
    char *text = strstr(g_response, "\"universeId\"");
    if (!text || !(text = strchr(text, ':'))) {
        return 0;
    }
    unsigned long long id = strtoull(text + 1, NULL, 10);
    swprintf(url, 160, L"/v1/games?universeIds=%llu", id);
    if (!id || !fetch_web_text(L"games.roblox.com", url)) {
        return 0;
    }
    text = strstr(g_response, "\"name\"");
    if (!text || !(text = strchr(text, ':'))) {
        return 0;
    }
    text++;
    text += strspn(text, " \t\r\n");
    if (*text != '"') {
        return 0;
    }

    char *cursor = text + 1;
    while (*cursor && *cursor != '"') {
        if ((unsigned char)*cursor < 32) {
            return 0;
        }
        if (*cursor == '\\' && cursor[1]) {
            cursor++;
        }
        cursor++;
    }
    if (*cursor != '"' || cursor - text < 2 || cursor - text >= 766) {
        return 0;
    }
    memcpy(name, text, cursor - text + 1);
    name[cursor - text + 1] = 0;
    return 1;
}

static int send_packet(HANDLE handle, DWORD operation, const char *data) {
    DWORD length = (DWORD)strlen(data), written;
    char text[4096];
    if (length > sizeof text - 8) {
        return 0;
    }
    memcpy(text, &operation, 4);
    memcpy(text + 4, &length, 4);
    memcpy(text + 8, data, length);
    return WriteFile(handle, text, length + 8, &written, NULL) && written == length + 8;
}

static int read_bytes(HANDLE handle, void *destination, DWORD left) {
    DWORD length;
    while (left) {
        if (!ReadFile(handle, destination, left, &length, NULL) || !length) {
            return 0;
        }
        destination = (char *)destination + length;
        left -= length;
    }
    return 1;
}

static int read_reply(HANDLE handle) {
    DWORD header[2];
    while (read_bytes(handle, header, 8) && header[1] < sizeof g_frame && read_bytes(handle, g_frame, header[1])) {
        g_frame[header[1]] = 0;
        if (header[0] == 3 && send_packet(handle, 4, g_frame)) {
            continue;
        }
        return header[0] == 1 && !strstr(g_frame, "\"ERROR\"");
    }
    return 0;
}

static HANDLE connect_discord(void) {
    char path[64];
    for (int i = 0; i < 10; i++) {
        snprintf(path, sizeof path, "\\\\.\\pipe\\discord-ipc-%d", i);
        HANDLE handle = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING,
                                    SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, NULL);
        if (handle == INVALID_HANDLE_VALUE) {
            continue;
        }
        if (send_packet(handle, 0, "{\"v\":1,\"client_id\":\"1584048275995103314\"}") && read_reply(handle) &&
            strstr(g_frame, "\"READY\"")) {
            return handle;
        }
        CloseHandle(handle);
    }
    return NULL;
}

static HANDLE open_roblox_log(void) {
    char folder[640], path[1024];
    snprintf(folder, sizeof folder, "%s\\Users\\player\\Library\\Logs\\Roblox", g_mac_root);
    snprintf(path, sizeof path, "%s\\*_Player_*.log", folder);
    WIN32_FIND_DATAA entry;
    HANDLE search = FindFirstFileA(path, &entry), log = NULL;
    if (search == INVALID_HANDLE_VALUE) {
        return NULL;
    }
    do {
        if (CompareFileTime(&entry.ftCreationTime, &g_started) < 0) {
            continue;
        }
        snprintf(path, sizeof path, "%s\\%s", folder, entry.cFileName);
        log = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                          OPEN_EXISTING, 0, NULL);
        if (log != INVALID_HANDLE_VALUE) {
            break;
        }
        log = NULL;
    } while (FindNextFileA(search, &entry));
    FindClose(search);
    return log;
}

static DWORD WINAPI discord_status_thread(void *unused) {
    (void)unused;
    HANDLE log = NULL, handle = NULL;
    unsigned long long place = 0;
    time_t start = time(NULL), retry = 0, refresh = 0;
    char name[768] = "", text[8192], message[2048], button[200];
    DWORD used = 0, length;
    for (;;) {
        if (!log) {
            log = open_roblox_log();
        }
        while (log && ReadFile(log, text, sizeof text, &length, NULL) && length) {
            for (DWORD i = 0; i < length; i++) {
                if (text[i] != '\n') {
                    if (used < sizeof g_line - 1) {
                        g_line[used++] = text[i];
                    }
                    continue;
                }
                g_line[used] = 0;
                used = 0;
                char *join = strstr(g_line, "Joining game ");
                unsigned long long next = place;
                if (join && (join = strstr(join, "place "))) {
                    next = strtoull(join + 6, NULL, 10);
                } else if (strstr(g_line, "leaveUGCGame") || strstr(g_line, "Disconnect reason received") ||
                           strstr(g_line, "disconnectReplicator") || strstr(g_line, "leaveGameInternal") ||
                           (strstr(g_line, "UgcExperienceController") && strstr(g_line, "leaveGame"))) {
                    next = 0;
                }
                if (next != place) {
                    place = next;
                    name[0] = 0;
                    retry = refresh = 0;
                    start = time(NULL);
                }
            }
        }
        if (!handle) {
            handle = connect_discord();
            refresh = 0;
        }
        if (handle && place && !name[0] && time(NULL) >= retry) {
            retry = time(NULL) + 60;
            if (find_game_name(place, name)) {
                refresh = 0;
            }
        }
        if (handle && time(NULL) >= refresh) {
            button[0] = 0;
            if (place) {
                snprintf(button, sizeof button,
                         ",\"buttons\":[{\"label\":\"View Game\",\"url\":\"https://www.roblox.com/games/%llu\"}]",
                         place);
            }
            snprintf(
                message, sizeof message,
                "{\"cmd\":\"SET_ACTIVITY\",\"args\":{\"pid\":%lu,\"activity\":{\"name\":\"Roblox Mac On Windows (No "
                "VM)\",\"details\":%s,\"state\":\"%s\",\"timestamps\":{\"start\":%lld}%s}},\"nonce\":\"%llu\"}",
                GetCurrentProcessId(),
                name[0] ? name
                : place ? "\"Playing Roblox\""
                        : "\"Browsing Roblox\"",
                place ? "In game" : "In the app", (long long)start, button, GetTickCount64());
            if (!send_packet(handle, 1, message) || !read_reply(handle)) {
                CloseHandle(handle);
                handle = NULL;
            }
            refresh = time(NULL) + 45;
        }
        DWORD available;
        if (handle && (!PeekNamedPipe(handle, NULL, 0, NULL, &available, NULL) || (available && !read_reply(handle)))) {
            CloseHandle(handle);
            handle = NULL;
        }
        Sleep(handle ? 2000 : 6000);
    }
    return 0;
}

void start_discord_status(void) {
    FILETIME exit_time, kernel, user;
    if (!GetProcessTimes(GetCurrentProcess(), &g_started, &exit_time, &kernel, &user)) {
        return;
    }
    HANDLE thread = CreateThread(NULL, 0, discord_status_thread, NULL, 0, NULL);
    if (thread) {
        CloseHandle(thread);
    }
}
