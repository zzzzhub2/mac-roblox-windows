#include "app.h"
#include "functions.h"
#include "kernel.h"

#define ROBLOX_PATH "/Applications/Roblox.app/Contents/MacOS/RobloxPlayer"
#define SETTINGS_FOLDER "\\Users\\player\\Library\\Roblox"
#define UNLIMITED_FPS "5000"

enum { RESOURCE_COMMPAGE = 101, RESOURCE_PATCHES = 102, RESOURCE_SETTINGS = 104 };

typedef struct {
    const char *cache_path;
    const char *data_folder;
    const char *program;
    int argument_count;
    char **arguments;
    int check_imports_only;
} StartOptions;

extern MacImage *g_main_image;
extern int g_unresolved_count;
extern char g_data_folder[MAX_PATH];

char g_files_dir[MAX_PATH];
int g_is_packed;
char g_data_folder[MAX_PATH];
static char g_cache_path[MAX_PATH];

static void print_usage(void) {
    fprintf(stderr, "usage: macload --root <macOS root dir> --cache <dyld_shared_cache_x86_64h> --data <dir> "
                    "[--bind-only] [-v] <mac path of executable> [args...]\n");
    ExitProcess(2);
}

static void use_cache_file(const char *path) {
    snprintf(g_cache_path, sizeof g_cache_path, "%s", path);
    snprintf(g_mac_root, sizeof g_mac_root, "%s\\root", g_files_dir);
}

static int find_files_nearby(void) {
    static const char *const folders[] = {"macdata", "..\\macdata", "..\\..\\mac-native-data",
                                          "..\\..\\..\\mac-native-data", "..\\mac-native-data"};
    static const char *const cache_folders[] = {"dyld-mini", "dyld-slim", "dyld"};
    char own_folder[MAX_PATH];
    GetModuleFileNameA(NULL, own_folder, sizeof own_folder);
    *strrchr(own_folder, '\\') = 0;
    for (size_t i = 0; i < sizeof folders / sizeof *folders; i++) {
        char folder[MAX_PATH * 2], cache_path[MAX_PATH * 2];
        snprintf(folder, sizeof folder, "%s\\%s", own_folder, folders[i]);
        if (!GetFullPathNameA(folder, MAX_PATH, g_files_dir, NULL)) {
            continue;
        }
        for (size_t k = 0; k < sizeof cache_folders / sizeof *cache_folders; k++) {
            snprintf(cache_path, sizeof cache_path, "%s\\%s\\dyld_shared_cache_x86_64h", g_files_dir, cache_folders[k]);
            if (file_exists(cache_path)) {
                use_cache_file(cache_path);
                return 1;
            }
        }
    }
    return 0;
}

int find_mac_files(void) {
    if (find_files_nearby()) {
        return file_exists(g_mac_root);
    }
    g_is_packed = open_packed_files(g_files_dir, sizeof g_files_dir);
    if (!g_is_packed) {
        return 0;
    }
    char cache_path[MAX_PATH * 2];
    snprintf(cache_path, sizeof cache_path, "%s\\dyld-mini\\dyld_shared_cache_x86_64h", g_files_dir);
    use_cache_file(cache_path);
    return file_exists(g_cache_path);
}

static void write_resource_file(int resource_id, const char *path) {
    HRSRC resource = FindResourceA(NULL, MAKEINTRESOURCEA(resource_id), (LPCSTR)RT_RCDATA);
    if (!resource) {
        return;
    }
    void *data = LockResource(LoadResource(NULL, resource));
    DWORD bytes_written;
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
    if (file != INVALID_HANDLE_VALUE) {
        WriteFile(file, data, SizeofResource(NULL, resource), &bytes_written, 0);
        CloseHandle(file);
    }
}

static void prepare_data_folder(void) {
    char path[MAX_PATH * 2], local_app_data[MAX_PATH];
    GetEnvironmentVariableA("LOCALAPPDATA", local_app_data, sizeof local_app_data);
    snprintf(path, sizeof path, "%s\\MacRoblox", local_app_data);
    snprintf(g_data_folder, sizeof g_data_folder, "%s", path);
    CreateDirectoryA(g_data_folder, 0);
    snprintf(path, sizeof path, "%s\\commpage.bin", g_data_folder);
    write_resource_file(RESOURCE_COMMPAGE, path);
    snprintf(path, sizeof path, "%s\\kernel_patches.bin", g_data_folder);
    write_resource_file(RESOURCE_PATCHES, path);

    static char images_setting[MAX_PATH * 2], gaps_setting[MAX_PATH * 2];
    snprintf(images_setting, sizeof images_setting, "ROBLOX_LIST_LIBRARIES=%s\\used_libraries.txt", g_data_folder);
    snprintf(gaps_setting, sizeof gaps_setting, "ROBLOX_LIST_FETCHED_CODE=%s\\healed.txt", g_data_folder);
    putenv(images_setting);
    putenv(gaps_setting);
}

static int replace_setting(char *text, size_t capacity, const char *key, const char *value) {
    char *start = strstr(text, key);
    if (!start || strlen(text) + strlen(value) >= capacity) {
        return 0;
    }
    start += strlen(key);
    char *end = strchr(start, '<');
    if (!end) {
        return 0;
    }
    memmove(start + strlen(value), end, strlen(end) + 1);
    memcpy(start, value, strlen(value));
    return 1;
}

static int read_setting(const char *text, const char *key) {
    const char *start = strstr(text, key);
    return start ? atoi(start + strlen(key)) : -1;
}

static void adjust_settings_file(const char *path, int has_weak_graphics, int is_first_start) {
    static const char fps_key[] = "<int name=\"FramerateCap\">";
    static char text[65536];
    FILE *file = fopen(path, "rb");
    if (!file) {
        return;
    }
    size_t length = fread(text, 1, sizeof text - 1, file);
    fclose(file);
    text[length] = 0;
    if (length == sizeof text - 1) {
        return;
    }

    int is_changed = 0, fps = read_setting(text, fps_key);
    if (strstr(text, fps_key) && !has_weak_graphics && (fps <= 0 || fps == 240)) {
        is_changed |= replace_setting(text, sizeof text, fps_key, UNLIMITED_FPS);
    } else if (has_weak_graphics && fps == atoi(UNLIMITED_FPS)) {
        is_changed |= replace_setting(text, sizeof text, fps_key, "240");
    }
    if (has_weak_graphics && is_first_start) {
        is_changed |= replace_setting(text, sizeof text, "<token name=\"SavedQualityLevel\">", "0");
        is_changed |= replace_setting(text, sizeof text, "<int name=\"GraphicsQualityLevel\">", "0");
    }
    if (is_changed && (file = fopen(path, "wb"))) {
        fwrite(text, 1, strlen(text), file);
        fclose(file);
    }
}

static void prepare_roblox_settings(void) {
    char pattern[MAX_PATH * 2], path[MAX_PATH * 3];
    int has_weak_graphics = is_software_graphics() || gpu_memory_mb() < 3000, is_first_start = 0;
    WIN32_FIND_DATAA found;
    snprintf(pattern, sizeof pattern, "%s" SETTINGS_FOLDER "\\GlobalBasicSettings_*.xml", g_mac_root);
    HANDLE search = FindFirstFileA(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) {
        snprintf(path, sizeof path, "%s" SETTINGS_FOLDER "\\GlobalBasicSettings_13.xml", g_mac_root);
        create_folders(path);
        write_resource_file(RESOURCE_SETTINGS, path);
        is_first_start = 1;
        search = FindFirstFileA(pattern, &found);
    }
    if (search == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        snprintf(path, sizeof path, "%s" SETTINGS_FOLDER "\\%s", g_mac_root, found.cFileName);
        adjust_settings_file(path, has_weak_graphics, is_first_start);
    } while (FindNextFileA(search, &found));
    FindClose(search);
}

static int prepare_double_click_start(StartOptions *options) {
    static char *arguments[] = {(char *)ROBLOX_PATH, NULL};
    start_launcher();
    if (!find_mac_files()) {
        MessageBoxA(NULL,
                    "The macOS system files were not found.\n\nPut a \"macdata\" folder (with \"root\" and \"dyld\" "
                    "inside) next to this program. They are Apple's files, so each person has to copy them from their "
                    "own Mac.",
                    "Roblox", MB_ICONINFORMATION);
        return 0;
    }
    prepare_data_folder();
    prepare_roblox_settings();
    g_quiet = 1;
    *options = (StartOptions){.cache_path = g_cache_path,
                              .data_folder = g_data_folder,
                              .program = ROBLOX_PATH,
                              .argument_count = 1,
                              .arguments = arguments};
    return 1;
}

static void read_command_line(StartOptions *options, int argc, char **argv) {
    memset(options, 0, sizeof *options);
    for (int i = 1; i < argc; i++) {
        int has_value = i + 1 < argc;
        if (!strcmp(argv[i], "--root") && has_value) {
            snprintf(g_mac_root, sizeof g_mac_root, "%s", argv[++i]);
        } else if (!strcmp(argv[i], "--cache") && has_value) {
            options->cache_path = argv[++i];
        } else if (!strcmp(argv[i], "--data") && has_value) {
            options->data_folder = argv[++i];
        } else if (!strcmp(argv[i], "--bind-only")) {
            options->check_imports_only = 1;
        } else if (!strcmp(argv[i], "-v")) {
            g_log_level = LEVEL_TRACE;
        } else {
            options->program = argv[i];
            options->argument_count = argc - i;
            options->arguments = argv + i;
            break;
        }
    }
    if (!g_mac_root[0] || !options->cache_path || !options->data_folder || !options->program) {
        print_usage();
    }
    snprintf(g_data_folder, sizeof g_data_folder, "%s", options->data_folder);
}

static MacImage *load_program_and_libraries(const StartOptions *options) {
    char path[MAX_PATH * 2], host_path[MAX_PATH];
    snprintf(path, sizeof path, "%s\\commpage.bin", options->data_folder);
    map_commpage(path);

    mac_path_to_host(options->program, host_path, sizeof host_path);
    report_loading_file(options->program);
    MacImage *program = load_macho(options->program, host_path, 1);
    if (!program) {
        stop_with_error("cannot load %s (%s)", options->program, host_path);
    }
    report_loading_file("System/Library/dyld/dyld_shared_cache_x86_64h");
    map_shared_cache(options->cache_path);
    snprintf(path, sizeof path, "%s\\kernel_patches.bin", options->data_folder);
    cache_apply_patches(path);
    return program;
}

static int check_imports(MacImage *program, uint64_t started) {
    fix_up_macho(program);
    LOG_INFO("bind complete in %llu ms: %d images loaded, %d unresolved imports",
             (unsigned long long)(GetTickCount64() - started), g_loaded_count, g_unresolved_count);
    return g_unresolved_count ? 1 : 0;
}

static void start_mac_kernel(void) {
    char path[MAX_PATH * 2];
    record_used_cache_pages();
    load_links();
    snprintf(path, sizeof path, "%s\\etc\\resolv.conf", g_mac_root);
    write_resolv_conf(path);
    start_memory();
    start_mach();
    start_kernel();
    install_hooks();
}

int main(int argc, char **argv) {
    StartOptions options;
    char log_path[MAX_PATH * 2];
    if (argc > 1) {
        read_command_line(&options, argc, argv);
    } else if (!prepare_double_click_start(&options)) {
        return 1;
    }
    snprintf(log_path, sizeof log_path, "%s\\macload.log", options.data_folder);
    open_log_file(log_path);
    start_timing();
    choose_graphics_card();

    uint64_t started = GetTickCount64();
    MacImage *program = load_program_and_libraries(&options);
    if (options.check_imports_only) {
        return check_imports(program, started);
    }
    load_software_graphics();
    start_mac_kernel();
    if (g_quiet) {
        start_discord_status();
    }
    LOG_INFO("ready in %llu ms", (unsigned long long)(GetTickCount64() - started));
    start_dyld(program, options.argument_count, options.arguments);
}
