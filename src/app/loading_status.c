#include "app.h"
#include "functions.h"

#define STATUS_SIZE 512

volatile LONG g_frame_was_shown;
static char *g_shown_file;
static char *volatile g_loading_file;

static char *map_status(const char *run_id, int create) {
    char name[80];
    snprintf(name, sizeof name, "MacRoblox-%s-file", run_id);
    HANDLE section = create ? CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, STATUS_SIZE, name)
                            : OpenFileMappingA(FILE_MAP_WRITE, FALSE, name);
    char *view = section ? MapViewOfFile(section, FILE_MAP_WRITE, 0, 0, STATUS_SIZE) : NULL;
    if (section && !create) {
        CloseHandle(section);
    }
    return view;
}

void create_loading_status(const char *run_id) {
    if (g_shown_file) {
        UnmapViewOfFile(g_shown_file);
    }
    g_shown_file = map_status(run_id, 1);
}

void read_loading_file(wchar_t *text, size_t size) {
    text[0] = 0;
    if (g_shown_file && g_shown_file[0]) {
        char path[STATUS_SIZE];
        memcpy(path, g_shown_file, STATUS_SIZE);
        path[STATUS_SIZE - 1] = 0;
        MultiByteToWideChar(CP_UTF8, 0, path, -1, text, (int)size);
    }
}

void report_loading_file(const char *path) {
    static LONG is_open;
    if (!InterlockedExchange(&is_open, 1)) {
        const char *run_id = getenv("ROBLOX_RUN_ID");
        g_loading_file = run_id ? map_status(run_id, 0) : NULL;
    }
    char *shown = g_loading_file;
    if (!shown) {
        return;
    }
    static const char app_folder[] = "/Applications/Roblox.app/Contents/";
    if (!strncmp(path, app_folder, sizeof app_folder - 1)) {
        path += sizeof app_folder - 1;
    }
    size_t length = strlen(path);
    if (length > STATUS_SIZE - 2) {
        length = STATUS_SIZE - 2;
    }
    memcpy(shown, path, length);
    shown[length] = 0;
}

void stop_loading_reports(void) {
    g_frame_was_shown = 1;
    g_loading_file = NULL;
}
