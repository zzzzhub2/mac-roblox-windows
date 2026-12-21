#include "common.h"
#include "functions.h"

int g_log_level = LEVEL_INFO, g_quiet;
static FILE *g_log_file;
static CRITICAL_SECTION g_log_lock;
static int g_log_lock_ready;

void open_log_file(const char *path) {
    if (!g_log_lock_ready) {
        InitializeCriticalSection(&g_log_lock);
        g_log_lock_ready = 1;
    }
    g_log_file = fopen(path, "w");
}

void write_log(int level, const char *format, ...) {
    static const char *level_names[] = {"ERR ", "WARN", "INFO", "TRCE"};
    if (level > g_log_level) {
        return;
    }
    if (!g_log_lock_ready) {
        InitializeCriticalSection(&g_log_lock);
        g_log_lock_ready = 1;
    }
    char text[4096];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(text, sizeof text, format, arguments);
    va_end(arguments);
    EnterCriticalSection(&g_log_lock);
    unsigned long long milliseconds = GetTickCount64();
    if (!g_quiet) {
        fprintf(stderr, "[%s %5lu] %s\n", level_names[level], GetCurrentThreadId(), text);
    }
    if (g_log_file) {
        fprintf(g_log_file, "%llu [%s %5lu] %s\n", milliseconds, level_names[level], GetCurrentThreadId(), text);
        fflush(g_log_file);
    }
    LeaveCriticalSection(&g_log_lock);
}

_Noreturn void stop_with_error(const char *format, ...) {
    char text[4096];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(text, sizeof text, format, arguments);
    va_end(arguments);
    write_log(LEVEL_ERROR, "FATAL: %s", text);
    fflush(stderr);
    if (g_quiet) {
        MessageBoxA(NULL, text, "Roblox could not start", MB_ICONERROR);
    }
    ExitProcess(3);
}

char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *cursor = malloc(size);
    memcpy(cursor, text, size);
    return cursor;
}

void *allocate(size_t size, size_t length) {
    void *data = calloc(size ? size : 1, length ? length : 1);
    if (!data) {
        stop_with_error("out of memory");
    }
    return data;
}
