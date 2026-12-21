#include "kernel.h"
#include "functions.h"
#include <bcrypt.h>

uint64_t g_dyld_image_infos;
extern const char *g_mac_exe_path;
extern char **g_mac_argv;
extern int g_mac_argc;
extern char **g_mac_envp;

#define MAIN_STACK 0x800000ull

static uint64_t g_stack_pointer;

static uint64_t push_string(const char *text) {
    size_t size = strlen(text) + 1;
    g_stack_pointer -= size;
    memcpy((void *)g_stack_pointer, text, size);
    return g_stack_pointer;
}

static uint64_t random_u64(void) {
    uint64_t value = 0;
    BCryptGenRandom(NULL, (PUCHAR)&value, 8, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    return value;
}

_Noreturn void start_dyld(MacImage *mainimg, int argc, char **argv) {
    MacImage *dyld = cache_image_by_path("/usr/lib/dyld");
    if (!dyld) {
        stop_with_error("the shared cache has no dyld");
    }
    uint64_t start = find_symbol(dyld, "__dyld_start", 0, NULL);
    g_dyld_image_infos = find_symbol(dyld, "_dyld_all_image_infos", 0, NULL);
    if (!start || !g_dyld_image_infos) {
        stop_with_error("dyld entry points not found");
    }

    static uint64_t handoff[64];
    handoff[4] = g_dyld_image_infos;
    *(uint64_t *)(g_dyld_image_infos + 0x48) = (uint64_t)handoff;

    uint8_t *dynamic_data = g_cache_base + *(uint64_t *)(g_cache_base + 0x1F0);
    memcpy(dynamic_data, "dyld_data    v3", 16);
    *(uint64_t *)(dynamic_data + 0x10) = 0x1000010;
    *(uint64_t *)(dynamic_data + 0x18) = 0x100001;
    *(uint32_t *)(dynamic_data + 0x20) = 0x100;
    strcpy((char *)dynamic_data + 0x100, "/System/Library/dyld/dyld_shared_cache_x86_64h");
    *(uint32_t *)(dynamic_data + 0x24) = 0x80;
    strcpy((char *)dynamic_data + 0x80, "/System/Cryptexes/OS/");

    int err;
    uint64_t low = vm_map(0, MAIN_STACK, 3, 0, 0, 0, &err);
    if (!low) {
        stop_with_error("no memory for the main stack");
    }
    vm_touch(low, MAIN_STACK, 1);
    uint64_t top = low + MAIN_STACK;
    g_stack_pointer = top - 64;

    static const char *environment[] = {
        "HOME=/Users/player",    "USER=player",
        "LOGNAME=player",        "SHELL=/bin/zsh",
        "TMPDIR=/tmp/",          "PATH=/usr/bin:/bin:/usr/sbin:/sbin",
        "LANG=en_US.UTF-8",      "MallocNanoZone=0",
        "LSDONOTABORTIFNOASN=1", "__CF_USER_TEXT_ENCODING=0x1F5:0x0:0x0",
    };
    char apple_strings[12][1200];
    int apple_string_count = 0;
    snprintf(apple_strings[apple_string_count++], 1200, "executable_path=%s", mainimg->path);
    snprintf(apple_strings[apple_string_count++], 1200, "ptr_munge=0x%llx", (unsigned long long)random_u64());
    snprintf(apple_strings[apple_string_count++], 1200, "stack_guard=0x%llx",
             (unsigned long long)(random_u64() & ~0xFFull));
    snprintf(apple_strings[apple_string_count++], 1200, "malloc_entropy=0x%llx,0x%llx",
             (unsigned long long)random_u64(), (unsigned long long)random_u64());
    snprintf(apple_strings[apple_string_count++], 1200, "main_stack=0x%llx,0x%llx,0x%llx,0x%llx",
             (unsigned long long)top, MAIN_STACK, (unsigned long long)low, MAIN_STACK);
    snprintf(apple_strings[apple_string_count++], 1200, "th_port=0x%x", current_thread()->port);

    char extra[2048] = "";
    GetEnvironmentVariableA("ROBLOX_MAC_ENVIRONMENT", extra, sizeof extra);
    uint64_t argp[64], envp[64], applep[16];
    int argument_count = 0, environment_count = 0, apple_count = 0;
    for (int i = 0; i < apple_string_count; i++) {
        applep[apple_count++] = push_string(apple_strings[i]);
    }
    for (size_t i = 0; i < sizeof environment / sizeof *environment; i++) {
        envp[environment_count++] = push_string(environment[i]);
    }
    for (char *text = strtok(extra, ";"); text && environment_count < 63; text = strtok(NULL, ";")) {
        envp[environment_count++] = push_string(text);
    }
    for (int i = 0; i < argc && argument_count < 63; i++) {
        argp[argument_count++] = push_string(argv[i]);
    }

    uint64_t stub_address = vm_map(0, 0x4000, 3, 0, 0, 0, &err);
    mach_header_64 *stub_header = (mach_header_64 *)stub_address;
    *stub_header = (mach_header_64){MH_MAGIC_64, 0x01000007, 3, 7, 2, 2 * sizeof(segment_command_64), 0x85, 0};
    segment_command_64 *segment = (segment_command_64 *)(stub_header + 1);
    segment[0] = (segment_command_64){LC_SEGMENT_64, sizeof *segment, "__TEXT", 0, 0x2000, 0, 0x2000, 5, 5, 0, 0};
    segment[1] =
        (segment_command_64){LC_SEGMENT_64, sizeof *segment, "__LINKEDIT", 0x2000, 0x2000, 0x2000, 0x2000, 1, 1, 0, 0};

    int words = 1 + 1 + argument_count + 1 + environment_count + 1 + apple_count + 1;
    g_stack_pointer = (g_stack_pointer - (uint64_t)words * 8) & ~15ull;
    uint64_t *w = (uint64_t *)g_stack_pointer;
    *w++ = (uint64_t)mainimg->header;
    *w++ = (uint64_t)argument_count;
    g_mac_argv = (char **)w;
    g_mac_argc = argument_count;
    for (int i = 0; i < argument_count; i++) {
        *w++ = argp[i];
    }
    *w++ = 0;
    g_mac_envp = (char **)w;
    for (int i = 0; i < environment_count; i++) {
        *w++ = envp[i];
    }
    *w++ = 0;
    for (int i = 0; i < apple_count; i++) {
        *w++ = applep[i];
    }
    *w++ = 0;
    g_mac_exe_path = mainimg->path;

    mach_header_64 *mach_header = (mach_header_64 *)mainimg->header;
    uint8_t *command_bytes = (uint8_t *)(mach_header + 1);
    for (uint32_t i = 0; i < mach_header->ncmds; i++) {
        segment_command_64 *segment_value = (segment_command_64 *)command_bytes;
        if (segment_value->cmd == LC_SEGMENT_64 && segment_value->vmsize && (segment_value->initprot & 4)) {
            section_64 *section = (section_64 *)(segment_value + 1);
            for (uint32_t k = 0; k < segment_value->nsects; k++) {
                if (section[k].flags & 0x80000400u) {
                    patch_kernel_calls((uint8_t *)(section[k].addr + mainimg->offset), section[k].size,
                                       section[k].sectname);
                }
            }
        }
        if (segment_value->cmd == LC_SEGMENT_64 && segment_value->initprot) {
            vm_protect(segment_value->vmaddr + mainimg->offset, segment_value->vmsize, (int)segment_value->initprot);
        }
        command_bytes += segment_value->cmdsize;
    }

    LOG_INFO("starting Apple's dyld at %#llx, stack %#llx", (unsigned long long)start,
             (unsigned long long)g_stack_pointer);

    run_main_thread(start, g_stack_pointer, g_stack_pointer, stub_address, (uint64_t)g_cache_base, 0);
}
