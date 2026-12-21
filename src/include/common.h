#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAC __attribute__((sysv_abi))

typedef MAC uint64_t (*MacFunction0)(void);
typedef MAC uint64_t (*MacFunction1)(uint64_t);
typedef MAC uint64_t (*MacFunction2)(uint64_t, uint64_t);
typedef MAC uint64_t (*MacFunction3)(uint64_t, uint64_t, uint64_t);
typedef MAC uint64_t (*MacFunction4)(uint64_t, uint64_t, uint64_t, uint64_t);
typedef MAC uint64_t (*MacFunction5)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef MAC uint64_t (*MacFunction6)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

enum { LEVEL_ERROR = 0, LEVEL_WARNING = 1, LEVEL_INFO = 2, LEVEL_TRACE = 3 };

extern int g_log_level, g_quiet;
void open_log_file(const char *path);
void write_log(int level, const char *format, ...) __attribute__((format(printf, 2, 3)));
#define LOG_ERROR(...) write_log(LEVEL_ERROR, __VA_ARGS__)
#define LOG_WARNING(...) write_log(LEVEL_WARNING, __VA_ARGS__)
#define LOG_INFO(...) write_log(LEVEL_INFO, __VA_ARGS__)
#define LOG_TRACE(...)                           \
    do {                                         \
        if (g_log_level >= LEVEL_TRACE)          \
            write_log(LEVEL_TRACE, __VA_ARGS__); \
    } while (0)
_Noreturn void stop_with_error(const char *format, ...) __attribute__((format(printf, 1, 2)));

#define MH_MAGIC_64 0xFEEDFACFu
#define LC_REQ_DYLD 0x80000000u
#define LC_SEGMENT_64 0x19u
#define LC_SYMTAB 0x2u
#define LC_DYSYMTAB 0xBu
#define LC_LOAD_DYLIB 0xCu
#define LC_ID_DYLIB 0xDu
#define LC_LOAD_WEAK_DYLIB (0x18u | LC_REQ_DYLD)
#define LC_REEXPORT_DYLIB (0x1Fu | LC_REQ_DYLD)
#define LC_LAZY_LOAD_DYLIB 0x20u
#define LC_LOAD_UPWARD_DYLIB (0x23u | LC_REQ_DYLD)
#define LC_DYLD_INFO 0x22u
#define LC_DYLD_INFO_ONLY (0x22u | LC_REQ_DYLD)
#define LC_MAIN (0x28u | LC_REQ_DYLD)
#define LC_RPATH (0x1Cu | LC_REQ_DYLD)
#define LC_DYLD_EXPORTS_TRIE (0x33u | LC_REQ_DYLD)
#define LC_DYLD_CHAINED_FIXUPS (0x34u | LC_REQ_DYLD)
#define LC_FUNCTION_STARTS 0x26u

typedef struct {
    uint32_t magic, cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags, reserved;
} mach_header_64;

typedef struct {
    uint32_t cmd, cmdsize;
} load_command;

typedef struct {
    uint32_t cmd, cmdsize;
    char segname[16];
    uint64_t vmaddr, vmsize, fileoff, filesize;
    uint32_t maxprot, initprot, nsects, flags;
} segment_command_64;

typedef struct {
    char sectname[16], segname[16];
    uint64_t addr, size;
    uint32_t offset, align, reloff, nreloc, flags, reserved1, reserved2, reserved3;
} section_64;

typedef struct {
    uint32_t cmd, cmdsize, name_off, timestamp, current_version, compat_version;
} dylib_command;

typedef struct {
    uint32_t cmd, cmdsize, dataoff, datasize;
} linkedit_data_command;

typedef struct {
    uint32_t cmd, cmdsize, rebase_off, rebase_size, bind_off, bind_size, weak_bind_off, weak_bind_size, lazy_bind_off,
        lazy_bind_size, export_off, export_size;
} dyld_info_command;

typedef struct {
    uint32_t cmd, cmdsize;
    uint64_t entryoff, stacksize;
} entry_point_command;

typedef struct {
    uint32_t cmd, cmdsize, symoff, nsyms, stroff, strsize;
} symtab_command;

typedef struct {
    uint32_t n_strx;
    uint8_t n_type, n_sect;
    uint16_t n_desc;
    uint64_t n_value;
} nlist_64;

#define SECTION_TYPE 0xFFu
#define S_MOD_INIT_FUNC_POINTERS 0x9u
#define S_THREAD_LOCAL_VARIABLES 0x13u
#define S_INIT_FUNC_OFFSETS 0x16u

enum { DEP_NORMAL = 0, DEP_WEAK = 1, DEP_REEXPORT = 2, DEP_UPWARD = 3 };

typedef struct MacImage {
    char *path;
    uint8_t *header;
    int64_t offset;
    int in_cache;
    int cache_index;
    int dependency_count;
    char **dependency_paths;
    struct MacImage **dependencies;
    uint8_t *dependency_kinds;
    const uint8_t *trie;
    uint32_t trie_size;
    uint8_t *linkedit_base;
    int state;
    int loaded;
    struct MacImage *next_loaded;

    uint8_t *vm_lo, *vm_hi;

    uint32_t tlv_key;
    uint8_t *tlv_init;
    size_t tlv_init_size, tlv_size;
} MacImage;

extern uint8_t *g_cache_base;
extern uint64_t g_cache_original_base;
extern int64_t g_cache_offset;
extern uint64_t g_cache_size;
void map_shared_cache(const char *main_path);
void cache_apply_patches(const char *patch_file);
MacImage *cache_image_by_path(const char *path);
MacImage *cache_image_by_index(int index);
int cache_image_count(void);
const char *cache_image_path(int index);
void get_cache_info(uint64_t *base, uint64_t *size, uint8_t uuid[16]);
int cache_contains(const void *data);

void parse_image(MacImage *image);
MacImage *get_image_dependency(MacImage *image, int ordinal1);
uint64_t find_symbol(MacImage *image, const char *name, int depth, MacImage **found_in);
extern MacImage *g_loaded_head, *g_loaded_tail;
extern int g_loaded_count;
void mark_image_loaded(MacImage *image);
MacImage *find_image_at(const void *addr);
const char *describe_address(uint64_t addr, char *out, size_t size);

MacImage *load_macho(const char *mac_path, const char *host, int is_main);
uint64_t find_macho_entry(MacImage *image);

void map_commpage(const char *template_path);
uint64_t mach_time_now(void);

static inline uint64_t read_unsigned_leb(const uint8_t **cursor, const uint8_t *end) {
    uint64_t value = 0;
    int index = 0;
    while (*cursor < end) {
        uint8_t byte = *(*cursor)++;
        value |= (uint64_t)(byte & 0x7F) << index;
        index += 7;
        if (!(byte & 0x80)) {
            break;
        }
    }
    return value;
}

static inline int64_t read_signed_leb(const uint8_t **cursor, const uint8_t *end) {
    int64_t value = 0;
    int index = 0;
    uint8_t byte = 0;
    while (*cursor < end) {
        byte = *(*cursor)++;
        value |= (int64_t)(byte & 0x7F) << index;
        index += 7;
        if (!(byte & 0x80)) {
            break;
        }
    }
    if (index < 64 && (byte & 0x40)) {
        value |= -((int64_t)1 << index);
    }
    return value;
}

char *copy_string(const char *text);
void *allocate(size_t size, size_t length);
