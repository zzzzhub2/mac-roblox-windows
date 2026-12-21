#include "common.h"
#include "functions.h"

uint8_t *g_cache_base;
uint64_t g_cache_original_base;
int64_t g_cache_offset;
uint64_t g_cache_size;

typedef struct {
    uint64_t address, size, file_offset, rebase_offset, rebase_size, flags;
    uint32_t max_protection, protection;
    int file;
} CacheMapping;

typedef struct {
    HANDLE handle, section;
    uint64_t size;
    char path[MAX_PATH];
} CacheFile;

static CacheFile g_cache_files[16];

static struct {
    uint64_t lo, size, data_end;
} g_lazy_ranges[16];

static int g_lazy_range_count;
static uint64_t g_lazy_bytes;
static int g_file_count;
static CacheMapping g_mappings[128];
static int g_mapping_count;
static uint8_t *g_cache_header;
static uint64_t g_dynamic_offset, g_dynamic_size;
static uint8_t g_cache_uuid[16];

static uint64_t *g_image_addresses;
static char **g_image_paths;
static MacImage **g_images;
static int g_image_count;
static const uint8_t *g_path_trie;
static uint64_t g_path_trie_size;

static void read_cache_file(int file_index, uint64_t offset, void *destination, uint64_t size) {
    uint8_t *bytes = destination;
    while (size) {
        DWORD chunk = size > (64u << 20) ? (64u << 20) : (DWORD)size, bytes_read = 0;
        OVERLAPPED overlapped = {0};
        overlapped.Offset = (DWORD)offset;
        overlapped.OffsetHigh = (DWORD)(offset >> 32);
        if (!ReadFile(g_cache_files[file_index].handle, bytes, chunk, &bytes_read, &overlapped) ||
            bytes_read != chunk) {
            stop_with_error("read %s @%llx failed (%lu)", g_cache_files[file_index].path, (unsigned long long)offset,
                            GetLastError());
        }
        bytes += chunk;
        offset += chunk;
        size -= chunk;
    }
}

static int open_cache_file(const char *path) {
    CacheFile *cache_file = &g_cache_files[g_file_count];
    cache_file->handle = CreateFileA(path, GENERIC_READ | GENERIC_EXECUTE, FILE_SHARE_READ, 0, OPEN_EXISTING,
                                     FILE_FLAG_RANDOM_ACCESS, 0);
    if (cache_file->handle == INVALID_HANDLE_VALUE) {
        stop_with_error("cannot open cache file %s", path);
    }
    LARGE_INTEGER file_size;
    GetFileSizeEx(cache_file->handle, &file_size);
    cache_file->size = file_size.QuadPart;
    cache_file->section = CreateFileMappingA(cache_file->handle, 0, PAGE_EXECUTE_WRITECOPY, 0, 0, 0);
    if (!cache_file->section) {
        stop_with_error("CreateFileMapping %s failed (%lu)", path, GetLastError());
    }
    snprintf(cache_file->path, sizeof cache_file->path, "%s", path);
    return g_file_count++;
}

static void read_mappings(int file_index, const uint8_t *header) {
    uint32_t moff = *(uint32_t *)(header + 0x10), mcount = *(uint32_t *)(header + 0x14);
    uint32_t wsoff = *(uint32_t *)(header + 0x138), wscount = *(uint32_t *)(header + 0x13C);
    if (wscount) {
        for (uint32_t i = 0; i < wscount; i++) {
            const uint8_t *bytes = header + wsoff + i * 56;
            CacheMapping *mapping = &g_mappings[g_mapping_count++];
            memcpy(&mapping->address, bytes, 48);
            memcpy(&mapping->max_protection, bytes + 48, 8);
            mapping->file = file_index;
        }
    } else {
        for (uint32_t i = 0; i < mcount; i++) {
            const uint8_t *bytes = header + moff + i * 32;
            CacheMapping *mapping = &g_mappings[g_mapping_count++];
            memset(mapping, 0, sizeof *mapping);
            memcpy(&mapping->address, bytes, 24);
            memcpy(&mapping->max_protection, bytes + 24, 8);
            mapping->file = file_index;
        }
    }
}

static int is_range_free(uint64_t address, uint64_t size) {
    uint64_t end = address + size;
    while (address < end) {
        MEMORY_BASIC_INFORMATION region_info;
        if (!VirtualQuery((void *)address, &region_info, sizeof region_info)) {
            return 0;
        }
        if (region_info.State != MEM_FREE) {
            return 0;
        }
        address = (uint64_t)region_info.BaseAddress + region_info.RegionSize;
    }
    return 1;
}

typedef struct {
    uint32_t version, page_size, page_starts_offset, page_starts_count, page_extras_offset, page_extras_count;
    uint64_t delta_mask, value_add;
} RebaseInfo;

static uint64_t apply_rebase_info(uint8_t *mapping_rt, const uint8_t *info) {
    const RebaseInfo *rebase = (const RebaseInfo *)info;
    if (rebase->version != 2) {
        stop_with_error("unsupported slide info version %u", rebase->version);
    }
    const uint16_t *starts = (const uint16_t *)(info + rebase->page_starts_offset);
    const uint16_t *extras = (const uint16_t *)(info + rebase->page_extras_offset);
    uint64_t delta_mask = rebase->delta_mask, value_mask = ~delta_mask;
    int delta_shift = __builtin_ctzll(delta_mask) - 2;
    uint64_t fixed = 0;
    for (uint32_t i = 0; i < rebase->page_starts_count; i++) {
        uint16_t page_start = starts[i];
        if (page_start == 0x4000) {
            continue;
        }
        uint8_t *page = mapping_rt + (uint64_t)i * rebase->page_size;
        for (int error = 0;; error++) {
            uint16_t start_entry = (page_start & 0x8000) ? extras[(page_start & 0x3FFF) + error] : page_start;
            uint32_t offset = (uint32_t)(start_entry & 0x3FFF) * 4;
            uint64_t delta = 1;
            while (delta) {
                uint64_t *location = (uint64_t *)(page + offset);
                uint64_t raw_value = *location;
                delta = (raw_value & delta_mask) >> delta_shift;
                uint64_t value = raw_value & value_mask;
                if (value) {
                    value += rebase->value_add + (uint64_t)g_cache_offset;
                }
                *location = value;
                offset += (uint32_t)delta;
                fixed++;
            }
            if (!(page_start & 0x8000) || (start_entry & 0x8000)) {
                break;
            }
        }
    }
    return fixed;
}

static int load_symbol_piece(uint64_t u);

typedef struct {
    char magic[8];
    uint8_t uuid[16];
    uint64_t base, stamp;
    uint32_t n, pad;

    struct {
        uint64_t addr, size, off;
    } g[64];
} RebasedHeader;

static void get_rebased_path(char *text, size_t size) {
    snprintf(text, size, "%s.rebased", g_cache_files[0].path);
}

static void fill_rebased_header(RebasedHeader *header, void *grp_, int group_count) {
    struct {
        int i, j;
        uint64_t addr, size, end;
    } *groups = grp_;

    memset(header, 0, sizeof *header);
    memcpy(header->magic, "MACREB2", 8);
    memcpy(header->uuid, g_cache_uuid, 16);
    header->base = (uint64_t)g_cache_base;
    header->n = (uint32_t)group_count;
    FILETIME file_time;
    if (GetFileTime(g_cache_files[0].handle, NULL, NULL, &file_time)) {
        header->stamp = (uint64_t)file_time.dwHighDateTime << 32 | file_time.dwLowDateTime;
    }
    uint64_t offset = 0x10000;
    for (int group = 0; group < group_count; group++) {
        header->g[group].addr = groups[group].addr;
        header->g[group].size = groups[group].size;
        header->g[group].off = offset;
        offset += (groups[group].size + 0xFFFF) & ~0xFFFFull;
    }
}

static int map_rebased_views(HANDLE file, const RebasedHeader *header) {
    HANDLE snapshot = CreateFileMappingA(file, 0, PAGE_WRITECOPY, 0, 0, 0);
    if (!snapshot) {
        return 0;
    }
    for (uint32_t group = 0; group < header->n; group++) {
        uint8_t *runtime = g_cache_base + (header->g[group].addr - g_cache_original_base);
        if (MapViewOfFileEx(snapshot, FILE_MAP_COPY, (DWORD)(header->g[group].off >> 32), (DWORD)header->g[group].off,
                            header->g[group].size, runtime) != runtime) {
            LOG_ERROR("rebased cache: mapping %#llx failed (%lu)", (unsigned long long)header->g[group].addr,
                      GetLastError());
            for (uint32_t k = 0; k < group; k++) {
                UnmapViewOfFile(g_cache_base + (header->g[k].addr - g_cache_original_base));
            }
            CloseHandle(snapshot);
            return 0;
        }
    }
    CloseHandle(snapshot);
    return 1;
}

static int map_rebased_file(void *groups, int group_count) {
    char path[MAX_PATH + 16];
    get_rebased_path(path, sizeof path);
    RebasedHeader want, have;
    fill_rebased_header(&want, groups, group_count);
    HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, 0, OPEN_EXISTING,
                              FILE_FLAG_RANDOM_ACCESS, 0);
    if (file == INVALID_HANDLE_VALUE) {
        return 0;
    }
    DWORD bytes_read = 0;
    LARGE_INTEGER file_size;
    int ok = ReadFile(file, &have, sizeof have, &bytes_read, 0) && bytes_read == sizeof have &&
             !memcmp(&have, &want, sizeof have) && GetFileSizeEx(file, &file_size) &&
             (uint64_t)file_size.QuadPart >= want.g[group_count - 1].off + want.g[group_count - 1].size &&
             map_rebased_views(file, &have);
    CloseHandle(file);
    return ok;
}

static int write_rebased_file(void *groups, int group_count) {
    char path[MAX_PATH + 16], other_path[MAX_PATH + 32];
    get_rebased_path(path, sizeof path);
    snprintf(other_path, sizeof other_path, "%s.%lu.tmp", path, GetCurrentProcessId());
    RebasedHeader header;
    fill_rebased_header(&header, groups, group_count);
    int ok = 1;
    HANDLE file = CreateFileA(other_path, GENERIC_READ | GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE) {
        return 0;
    }
    uint8_t *header_bytes = calloc(1, 0x10000);
    memcpy(header_bytes, &header, sizeof header);
    DWORD bytes_written;
    ok = WriteFile(file, header_bytes, 0x10000, &bytes_written, 0) && bytes_written == 0x10000;
    free(header_bytes);
    for (int group = 0; ok && group < group_count; group++) {
        LARGE_INTEGER position;
        position.QuadPart = (LONGLONG)header.g[group].off;
        ok = SetFilePointerEx(file, position, 0, FILE_BEGIN);
        for (uint64_t object = 0; ok && object < header.g[group].size; object += 0x1000000) {
            DWORD length =
                (DWORD)(header.g[group].size - object < 0x1000000 ? header.g[group].size - object : 0x1000000);
            ok = WriteFile(file, g_cache_base + (header.g[group].addr - g_cache_original_base) + object, length,
                           &bytes_written, 0) &&
                 bytes_written == length;
        }
    }
    CloseHandle(file);
    if (ok) {
        ok = MoveFileExA(other_path, path, MOVEFILE_REPLACE_EXISTING);
    }
    if (!ok) {
        LOG_WARNING("rebased cache: could not save %s (%lu); data stays in memory", path, GetLastError());
        DeleteFileA(other_path);
        return 0;
    }
    for (int group = 0; group < group_count; group++) {
        VirtualFree(g_cache_base + (header.g[group].addr - g_cache_original_base), 0, MEM_RELEASE);
    }
    if (!map_rebased_file(groups, group_count)) {
        stop_with_error("The rebased Mac files beside the cache could not be mapped. Try \"Repair\".");
    }
    return 1;
}

void map_shared_cache(const char *main_path) {
    int main_file = open_cache_file(main_path);

    enum { HDRLEN = 0x100000 };

    uint8_t *hdrbuf = malloc(HDRLEN);
    read_cache_file(main_file, 0, hdrbuf, HDRLEN);
    if (memcmp(hdrbuf, "dyld_v1", 7)) {
        stop_with_error("%s is not a dyld shared cache", main_path);
    }
    g_cache_header = hdrbuf;
    memcpy(g_cache_uuid, hdrbuf + 0x58, 16);
    g_cache_original_base = *(uint64_t *)(hdrbuf + 0xE0);
    g_cache_size = *(uint64_t *)(hdrbuf + 0xE8);
    g_dynamic_offset = *(uint64_t *)(hdrbuf + 0x1F0);
    g_dynamic_size = *(uint64_t *)(hdrbuf + 0x1F8);
    read_mappings(main_file, hdrbuf);
    uint32_t sc_off = *(uint32_t *)(hdrbuf + 0x188), sc_count = *(uint32_t *)(hdrbuf + 0x18C);
    for (uint32_t i = 0; i < sc_count; i++) {
        const char *suffix = (const char *)hdrbuf + sc_off + i * 56 + 24;
        char path[MAX_PATH];
        snprintf(path, sizeof path, "%s%s", main_path, suffix);
        int file_index = open_cache_file(path);
        uint8_t subcache_header[0x4000];
        read_cache_file(file_index, 0, subcache_header, sizeof subcache_header);
        read_mappings(file_index, subcache_header);
    }

    for (int i = 0; i < g_mapping_count; i++) {
        for (int j = i + 1; j < g_mapping_count; j++) {
            if (g_mappings[j].address < g_mappings[i].address) {
                CacheMapping swapped = g_mappings[i];
                g_mappings[i] = g_mappings[j];
                g_mappings[j] = swapped;
            }
        }
    }

    uint64_t span = g_cache_size;
    uint64_t cands[] = {0x7E0000000000ull, 0x7D0000000000ull, 0x7C0000000000ull,
                        0x6E0000000000ull, 0x5E0000000000ull, 0x4E0000000000ull};
    uint64_t base = 0;
    if (is_range_free(g_cache_original_base, span)) {
        base = g_cache_original_base;
    }
    for (size_t i = 0; !base && i < sizeof cands / sizeof *cands; i++) {
        if (is_range_free(cands[i], span)) {
            base = cands[i];
        }
    }
    if (!base) {
        stop_with_error("no free %llu GB region for the shared cache", (unsigned long long)(span >> 30));
    }
    g_cache_base = (uint8_t *)base;
    g_cache_offset = (int64_t)(base - g_cache_original_base);
    LOG_INFO("shared cache: %d files, %d mappings, region %#llx+%#llx mapped at %#llx (slide %+lld)", g_file_count,
             g_mapping_count, (unsigned long long)g_cache_original_base, (unsigned long long)span,
             (unsigned long long)base, (long long)g_cache_offset);

    uint64_t started = GetTickCount64(), slid = 0;

    struct {
        int i, j;
        uint64_t addr, size, end;
    } groups[64];

    int group_count = 0, nslid = 0;
    for (int i = 0; i < g_mapping_count;) {
        CacheMapping *mapping = &g_mappings[i];
        uint8_t *runtime = g_cache_base + (mapping->address - g_cache_original_base);
        if ((mapping->protection & 4) && !(mapping->address & 0xFFFF) && !(mapping->file_offset & 0xFFFF)) {
            void *mapped_value = MapViewOfFileEx(g_cache_files[mapping->file].section, FILE_MAP_COPY | FILE_MAP_EXECUTE,
                                                 (DWORD)(mapping->file_offset >> 32), (DWORD)mapping->file_offset,
                                                 mapping->size, runtime);
            if (mapped_value != runtime) {
                stop_with_error("MapViewOfFileEx %#llx failed (%lu)", (unsigned long long)mapping->address,
                                GetLastError());
            }
            i++;
            continue;
        }
        int j = i;
        uint64_t end = mapping->address + mapping->size;
        while (j + 1 < g_mapping_count && g_mappings[j + 1].address == end && !(g_mappings[j + 1].protection & 4)) {
            j++;
            end += g_mappings[j].size;
        }
        uint64_t extra = (g_dynamic_offset && g_cache_original_base + g_dynamic_offset == end) ? g_dynamic_size : 0;
        uint64_t gsize = end - mapping->address + extra;

        int lazy = g_lazy_range_count < 16 && !getenv("ROBLOX_LOAD_ALL_LIBRARIES");
        for (int k = i; k <= j && lazy; k++) {
            lazy = !g_mappings[k].rebase_size && (g_mappings[k].protection & 7) == 1;
        }
        if (lazy) {
            if (VirtualAlloc(runtime, gsize, MEM_RESERVE, PAGE_NOACCESS) != runtime) {
                stop_with_error("VirtualAlloc cache group %#llx+%#llx failed (%lu)",
                                (unsigned long long)mapping->address, (unsigned long long)gsize, GetLastError());
            }
            g_lazy_ranges[g_lazy_range_count].lo = mapping->address;
            g_lazy_ranges[g_lazy_range_count].size = gsize;
            g_lazy_ranges[g_lazy_range_count++].data_end = end;
            g_lazy_bytes += end - mapping->address;
            if (extra) {
                load_symbol_piece(end);
            }
            i = j + 1;
            continue;
        }
        if (group_count < 64) {
            groups[group_count].i = i;
            groups[group_count].j = j;
            groups[group_count].addr = mapping->address;
            groups[group_count].size = gsize;
            groups[group_count].end = end;
            nslid += extra == 0 && !(mapping->address & 0xFFFF);
            group_count++;
        } else {
            stop_with_error("too many cache data groups");
        }
        i = j + 1;
    }

    int mapped = nslid == group_count && !getenv("ROBLOX_LOAD_ALL_LIBRARIES") && map_rebased_file(groups, group_count);
    for (int group = 0; !mapped && group < group_count; group++) {
        uint8_t *runtime = g_cache_base + (groups[group].addr - g_cache_original_base);
        void *mapped_value = VirtualAlloc(runtime, groups[group].size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        if (mapped_value != runtime) {
            stop_with_error("VirtualAlloc cache group %#llx+%#llx failed (%lu)", (unsigned long long)groups[group].addr,
                            (unsigned long long)groups[group].size, GetLastError());
        }
        for (int k = groups[group].i; k <= groups[group].j; k++) {
            CacheMapping *member = &g_mappings[k];
            uint8_t *member_runtime = g_cache_base + (member->address - g_cache_original_base);
            read_cache_file(member->file, member->file_offset, member_runtime, member->size);
            if (member->rebase_size) {
                uint8_t *rebase_info = malloc(member->rebase_size);
                read_cache_file(member->file, member->rebase_offset, rebase_info, member->rebase_size);
                slid += apply_rebase_info(member_runtime, rebase_info);
                free(rebase_info);
            }
        }
    }
    if (!mapped && nslid == group_count && !getenv("ROBLOX_LOAD_ALL_LIBRARIES") &&
        write_rebased_file(groups, group_count)) {
        mapped = 2;
    }
    if (mapped) {
        LOG_INFO("shared cache data %s", mapped == 2 ? "rebased and saved beside the cache; mapped from there"
                                                     : "mapped from the rebased copy");
    }
    LOG_INFO("shared cache mapped in %llu ms, %llu pointers rebased, %llu MB read when first used",
             (unsigned long long)(GetTickCount64() - started), (unsigned long long)slid,
             (unsigned long long)(g_lazy_bytes >> 20));

    uint32_t img_off = *(uint32_t *)(hdrbuf + 0x1C0), img_count = *(uint32_t *)(hdrbuf + 0x1C4);
    g_image_count = (int)img_count;
    g_image_addresses = allocate(g_image_count, 8);
    g_image_paths = allocate(g_image_count, sizeof(char *));
    g_images = allocate(g_image_count, sizeof(MacImage *));
    uint8_t *table = malloc((size_t)img_count * 32);
    read_cache_file(main_file, img_off, table, (uint64_t)img_count * 32);
    for (int i = 0; i < g_image_count; i++) {
        uint64_t address;
        uint32_t path_offset;
        memcpy(&address, table + i * 32, 8);
        memcpy(&path_offset, table + i * 32 + 24, 4);
        g_image_addresses[i] = address;
        char text[1024];
        read_cache_file(main_file, path_offset, text, sizeof text);
        text[1023] = 0;
        g_image_paths[i] = copy_string(text);
    }
    free(table);
    uint64_t trie_addr = *(uint64_t *)(hdrbuf + 0x108);
    g_path_trie_size = *(uint64_t *)(hdrbuf + 0x110);
    g_path_trie = g_cache_base + (trie_addr - g_cache_original_base);
}

int cache_contains(const void *data) {
    return (const uint8_t *)data >= g_cache_base && (const uint8_t *)data < g_cache_base + g_cache_size;
}

void get_cache_info(uint64_t *base, uint64_t *size, uint8_t uuid[16]) {
    if (base) {
        *base = (uint64_t)g_cache_base;
    }
    if (size) {
        *size = g_cache_size;
    }
    if (uuid) {
        memcpy(uuid, g_cache_uuid, 16);
    }
}

int cache_image_count(void) {
    return g_image_count;
}

const char *cache_image_path(int index) {
    return g_image_paths[index];
}

MacImage *cache_image_by_index(int index) {
    if (index < 0 || index >= g_image_count) {
        return NULL;
    }
    if (!g_images[index]) {
        MacImage *image = allocate(1, sizeof *image);
        image->path = g_image_paths[index];
        image->header = g_cache_base + (g_image_addresses[index] - g_cache_original_base);
        image->offset = g_cache_offset;
        image->in_cache = 1;
        image->cache_index = index;
        g_images[index] = image;
        parse_image(image);
    }
    return g_images[index];
}

const uint8_t *find_in_trie(const uint8_t *start, const uint8_t *end, const char *text) {
    const uint8_t *bytes = start;
    while (bytes < end) {
        const uint8_t *cursor = bytes;
        uint64_t term = read_unsigned_leb(&cursor, end);
        if (*text == 0 && term) {
            return cursor;
        }
        const uint8_t *children = cursor + term;
        if (children >= end) {
            return NULL;
        }
        uint8_t edge_count = *children++;
        const uint8_t *next = NULL;
        for (uint8_t i = 0; i < edge_count; i++) {
            const char *edge = (const char *)children;
            size_t length = strlen(edge);
            children += length + 1;
            uint64_t offset = read_unsigned_leb(&children, end);
            if (!next && strncmp(edge, text, length) == 0) {
                next = start + offset;
                text += length;
            }
        }
        if (!next) {
            return NULL;
        }
        bytes = next;
    }
    return NULL;
}

MacImage *cache_image_by_path(const char *path) {
    const uint8_t *bytes = find_in_trie(g_path_trie, g_path_trie + g_path_trie_size, path);
    if (bytes) {
        uint64_t index = read_unsigned_leb(&bytes, g_path_trie + g_path_trie_size);
        return cache_image_by_index((int)index);
    }
    for (int i = 0; i < g_image_count; i++) {
        if (!strcmp(g_image_paths[i], path)) {
            return cache_image_by_index(i);
        }
    }
    return NULL;
}

uint8_t *g_syscall_sites;
uint64_t *g_syscall_addresses;
size_t g_syscall_address_count;

static int cpu_has_rdpid(void) {
    static int value = -1;
    if (value < 0) {
        unsigned cpuid_a, cpuid_b, cpuid_c, cpuid_d;
        __asm__ volatile("cpuid" : "=a"(cpuid_a), "=b"(cpuid_b), "=c"(cpuid_c), "=d"(cpuid_d) : "a"(7), "c"(0));
        value = (cpuid_c >> 22) & 1;
        if (getenv("ROBLOX_NO_RDPID")) {
            value = 0;
        }
        LOG_INFO("processor: rdpid %s", value ? "available" : "not available, using the segment-limit method");
    }
    return value;
}

static int patch_cpu_number_stub(uint8_t *bytes) {
    int length = bytes[2] == 0x4C                       ? 10
                 : bytes[2] == 0x4D && bytes[4] == 0xB8 ? 12
                 : bytes[2] == 0x4D && bytes[4] == 0x48 ? 8
                                                        : 0,
        result = 0;
    if (!length || bytes[0] != 0x0F || bytes[1] != 0x01) {
        return 0;
    }
    if (length == 10) {
        result = ((bytes[7] >> 3) & 7) | (bytes[5] == 0x4C ? 8 : 0);
    }
    uint8_t *code = allocate_trampoline((uint64_t)bytes), *cursor = allocate_trampoline((uint64_t)bytes);
    int high_register = result >> 3, low_register = result & 7, k = 0;
    int32_t displacement;
    if (high_register) {
        code[k++] = 0x41;
    }
    code[k++] = (uint8_t)(0xB8 | low_register);
    code[k++] = 0x53;
    code[k] = code[k + 1] = code[k + 2] = 0;
    k += 3;
    if (high_register) {
        code[k++] = 0x45;
    }
    code[k++] = 0x0F;
    code[k++] = 0x03;
    code[k++] = (uint8_t)(0xC0 | low_register << 3 | low_register);
    code[k++] = 0xE9;
    displacement = (int32_t)(cursor - (code + k + 4));
    memcpy(code + k, &displacement, 4);
    k = 0;
    if (high_register) {
        cursor[k++] = 0x41;
    }
    cursor[k++] = 0xC1;
    cursor[k++] = (uint8_t)(0xE8 | low_register);
    cursor[k++] = 14;
    cursor[k++] = 0xE9;
    displacement = (int32_t)(bytes + length - (cursor + k + 4));
    memcpy(cursor + k, &displacement, 4);
    bytes[0] = 0xE9;
    displacement = (int32_t)(code - (bytes + 5));
    memcpy(bytes + 1, &displacement, 4);
    return 1;
}

static int patch_cpu_number(uint8_t *bytes) {
    if (!cpu_has_rdpid()) {
        return patch_cpu_number_stub(bytes);
    }
    static const uint8_t rdpid_rax[4] = {0xF3, 0x0F, 0xC7, 0xF8};
    if (bytes[0] != 0x0F || bytes[1] != 0x01) {
        return 0;
    }
    if (bytes[2] == 0x4C) {
        int result = (bytes[7] >> 3) & 7;
        uint8_t data_bytes[10], k = 0;
        data_bytes[k++] = 0xF3;
        if (bytes[5] == 0x4C) {
            data_bytes[k++] = 0x41;
        }
        data_bytes[k++] = 0x0F;
        data_bytes[k++] = 0xC7;
        data_bytes[k++] = (uint8_t)(0xF8 | result);
        while (k < 10) {
            data_bytes[k++] = 0x90;
        }
        memcpy(bytes, data_bytes, 10);
        return 1;
    }
    if (bytes[2] == 0x4D && bytes[4] == 0xB8) {
        static const uint8_t and_nop[8] = {0x25, 0xFF, 0x0F, 0, 0, 0x0F, 0x1F, 0x00};
        memcpy(bytes, rdpid_rax, 4);
        memcpy(bytes + 4, and_nop, 8);
        return 1;
    }
    if (bytes[2] == 0x4D && bytes[4] == 0x48) {
        static const uint8_t nop4[4] = {0x0F, 0x1F, 0x40, 0x00};
        memcpy(bytes, rdpid_rax, 4);
        memcpy(bytes + 4, nop4, 4);
        return 1;
    }
    return 0;
}

struct PatchRecord {
    uint64_t addr;
    uint8_t kind, pad[7];
};

static void apply_patch(const struct PatchRecord *r, long *cnt);
static void load_gap_list(void);
static int find_gap(uint64_t unslid);
static struct PatchRecord *g_patches;
static long g_patch_count;

void cache_apply_patches(const char *patch_file) {
    FILE *file = fopen(patch_file, "rb");
    if (!file) {
        stop_with_error("cannot open patch list %s", patch_file);
    }
    fseek(file, 0, SEEK_END);
    long count = ftell(file) / 16;
    fseek(file, 0, SEEK_SET);

    struct {
        uint64_t addr;
        uint8_t kind, pad[7];
    } *recs = malloc(count * 16);

    if (fread(recs, 16, count, file) != (size_t)count) {
        stop_with_error("short read %s", patch_file);
    }
    fclose(file);

    for (int i = 0; i < g_mapping_count; i++) {
        if (g_mappings[i].protection & 4) {
            DWORD old_protection;
            uint8_t *runtime = g_cache_base + (g_mappings[i].address - g_cache_original_base);
            if (!VirtualProtect(runtime, g_mappings[i].size, PAGE_EXECUTE_WRITECOPY, &old_protection)) {
                stop_with_error("VirtualProtect exec mapping failed (%lu)", GetLastError());
            }
        }
    }
    g_syscall_addresses = malloc(count * 8);
    g_patches = (struct PatchRecord *)recs;
    g_patch_count = count;
    long counts[4] = {0};
    load_gap_list();
    for (long i = 0; i < count; i++) {
        if (recs[i].kind == 2) {
            g_syscall_addresses[g_syscall_address_count++] =
                (uint64_t)(g_cache_base + (recs[i].addr - g_cache_original_base));
        }
        if (find_gap(recs[i].addr) < 0) {
            apply_patch(&g_patches[i], counts);
        }
    }

    FlushInstructionCache(GetCurrentProcess(), 0, 0);
    LOG_INFO("kernel boundary patched: %ld gs->fs, %ld syscall->ud2, %ld cpu-number reads, %ld mismatched", counts[1],
             counts[2], counts[3], counts[0]);
}

int is_cache_syscall(uint64_t rip) {
    size_t low = 0, high = g_syscall_address_count;
    while (low < high) {
        size_t middle = (low + high) / 2;
        if (g_syscall_addresses[middle] < rip) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low < g_syscall_address_count && g_syscall_addresses[low] == rip;
}

#include <psapi.h>
#define PIECE_SIZE 0x10000ull

typedef struct {
    uint64_t address, size;
} CacheGap;

static CacheGap *g_gaps;
static int g_gap_count;
static uint8_t *g_filled_gaps;
static HANDLE g_full_cache_files[16];
static SRWLOCK g_gap_lock = SRWLOCK_INIT;
static volatile LONG g_gaps_filled;

static int find_gap(uint64_t unslid) {
    int low = 0, high = g_gap_count;
    while (low < high) {
        int middle = (low + high) / 2;
        if (g_gaps[middle].address + g_gaps[middle].size <= unslid) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low < g_gap_count && g_gaps[low].address <= unslid ? low : -1;
}

static void apply_patch(const struct PatchRecord *record, long *counts) {
    uint8_t *bytes = g_cache_base + (record->addr - g_cache_original_base);
    int ok = 0;
    if (record->kind == 1) {
        if ((ok = *bytes == 0x65)) {
            *bytes = 0x64;
        }
    } else if (record->kind == 2) {
        if ((ok = bytes[0] == 0x0F && bytes[1] == 0x05)) {
            bytes[1] = 0x0B;
        }
    } else if (record->kind == 3) {
        ok = patch_cpu_number(bytes);
    }
    counts[ok ? record->kind : 0]++;
}

static void load_gap_list(void) {
    char path[MAX_PATH + 16];
    snprintf(path, sizeof path, "%s", g_cache_files[0].path);
    for (char *text = path; *text; text++) {
        if (*text == '/') {
            *text = '\\';
        }
    }
    char *cursor = strrchr(path, '\\');
    if (!cursor) {
        return;
    }
    strcpy(cursor, "\\holes.bin");
    FILE *file = fopen(path, "rb");
    if (!file) {
        return;
    }
    fseek(file, 0, SEEK_END);
    long count = ftell(file) / 16;
    fseek(file, 0, SEEK_SET);
    g_gaps = malloc(count * 16 + 16);
    g_gap_count = (int)fread(g_gaps, 16, count, file);
    fclose(file);
    uint64_t total = 0;
    for (int i = 0; i < g_gap_count; i++) {
        DWORD old_protection;
        total += g_gaps[i].size;
        if (!VirtualProtect(g_cache_base + (g_gaps[i].address - g_cache_original_base), g_gaps[i].size, PAGE_NOACCESS,
                            &old_protection)) {
            stop_with_error("trimmed cache: cannot protect %#llx (%lu)", (unsigned long long)g_gaps[i].address,
                            GetLastError());
        }
    }
    int have = 0;
    *cursor = 0;
    char *position = strrchr(path, '\\');
    if (position) {
        for (int i = 0; i < g_file_count; i++) {
            const char *character = g_cache_files[i].path, *base_name = character;
            for (; *character; character++) {
                if (*character == '/' || *character == '\\') {
                    base_name = character + 1;
                }
            }
            char other_path[MAX_PATH * 2];
            snprintf(other_path, sizeof other_path, "%.*s\\dyld\\%s", (int)(position - path), path, base_name);
            g_full_cache_files[i] = CreateFileA(other_path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
            have += g_full_cache_files[i] != INVALID_HANDLE_VALUE;
        }
    }
    g_filled_gaps = calloc(g_cache_size / PIECE_SIZE / 8 + 1, 1);
    LOG_INFO("trimmed cache: %d gaps, %llu MB left out, full copy %s", g_gap_count, (unsigned long long)(total >> 20),
             have == g_file_count ? "available" : "not present");
}

static void apply_patch(const struct PatchRecord *r, long *cnt);

static const char *find_gap_owner(uint64_t unslid) {
    uint64_t best = 0;
    const char *text = "?";
    for (int i = 0; i < g_image_count; i++) {
        if (g_image_addresses[i] <= unslid && g_image_addresses[i] > best) {
            best = g_image_addresses[i];
            text = g_image_paths[i];
        }
    }
    const char *name = strrchr(text, '/');
    return name ? name + 1 : text;
}

static uint8_t *g_loaded_pieces;
static SRWLOCK g_lazy_lock = SRWLOCK_INIT;
static volatile LONG g_lazy_piece_count;

static int load_symbol_piece(uint64_t address_value) {
    int group = -1;
    for (int i = 0; i < g_lazy_range_count; i++) {
        if (address_value >= g_lazy_ranges[i].lo && address_value < g_lazy_ranges[i].lo + g_lazy_ranges[i].size) {
            group = i;
        }
    }
    if (group < 0) {
        return 0;
    }
    uint64_t block = address_value & ~(PIECE_SIZE - 1),
             low = block < g_lazy_ranges[group].lo ? g_lazy_ranges[group].lo : block, high = block + PIECE_SIZE,
             gend = g_lazy_ranges[group].lo + g_lazy_ranges[group].size;
    if (high > gend) {
        high = gend;
    }
    uint64_t piece_index = (block - g_cache_original_base) / PIECE_SIZE;
    int ok = 1;
    AcquireSRWLockExclusive(&g_lazy_lock);
    if (!g_loaded_pieces) {
        g_loaded_pieces = calloc(g_cache_size / PIECE_SIZE / 8 + 1, 1);
    }
    if (!(g_loaded_pieces[piece_index / 8] >> (piece_index % 8) & 1)) {
        uint8_t *runtime = g_cache_base + (low - g_cache_original_base);
        DWORD old_protection;
        if (!VirtualAlloc(runtime, high - low, MEM_COMMIT, PAGE_READWRITE)) {
            ok = 0;
        }
        for (int i = 0; ok && i < g_mapping_count; i++) {
            CacheMapping *mapping = &g_mappings[i];
            uint64_t address = low > mapping->address ? low : mapping->address,
                     end_address = high < mapping->address + mapping->size ? high : mapping->address + mapping->size;
            if (address >= end_address) {
                continue;
            }
            uint64_t offset = mapping->file_offset + (address - mapping->address);
            DWORD bytes_read = 0;
            OVERLAPPED overlapped = {0};
            overlapped.Offset = (DWORD)offset;
            overlapped.OffsetHigh = (DWORD)(offset >> 32);
            if (!ReadFile(g_cache_files[mapping->file].handle, g_cache_base + (address - g_cache_original_base),
                          (DWORD)(end_address - address), &bytes_read, &overlapped) ||
                bytes_read != end_address - address) {
                ok = 0;
            }
        }
        uint64_t read_only_end = high < g_lazy_ranges[group].data_end ? high : g_lazy_ranges[group].data_end;
        if (ok && read_only_end > low &&
            !VirtualProtect(runtime, read_only_end - low, PAGE_READONLY, &old_protection)) {
            ok = 0;
        }
        if (ok) {
            g_loaded_pieces[piece_index / 8] |= (uint8_t)(1 << (piece_index % 8));
            InterlockedIncrement(&g_lazy_piece_count);
        }
    }
    ReleaseSRWLockExclusive(&g_lazy_lock);
    if (!ok) {
        stop_with_error("The Mac files could not be read (%#llx, error %lu).\n\nTry \"Repair\".",
                        (unsigned long long)address_value, GetLastError());
    }
    return 1;
}

long count_lazy_pieces(void) {
    return g_lazy_piece_count;
}

int load_cache_piece(uint64_t addr) {
    if (g_lazy_range_count && addr >= (uint64_t)g_cache_base && addr < (uint64_t)g_cache_base + g_cache_size &&
        load_symbol_piece(addr - (uint64_t)g_cache_base + g_cache_original_base)) {
        return 1;
    }
    if (!g_gap_count || addr < (uint64_t)g_cache_base || addr >= (uint64_t)g_cache_base + g_cache_size) {
        return 0;
    }
    uint64_t original_address = addr - (uint64_t)g_cache_base + g_cache_original_base,
             block = original_address & ~(PIECE_SIZE - 1);
    if (find_gap(original_address) < 0) {
        return 0;
    }
    uint64_t piece_index = (block - g_cache_original_base) / PIECE_SIZE;
    int ok = 1;
    LONG fresh = 0;
    AcquireSRWLockExclusive(&g_gap_lock);
    if (!(g_filled_gaps[piece_index / 8] >> (piece_index % 8) & 1)) {
        CacheMapping *mapping = NULL;
        for (int i = 0; i < g_mapping_count; i++) {
            if (block >= g_mappings[i].address && block < g_mappings[i].address + g_mappings[i].size) {
                mapping = &g_mappings[i];
            }
        }
        uint8_t *runtime = g_cache_base + (block - g_cache_original_base), *piece = malloc(PIECE_SIZE);
        DWORD bytes_read = 0, old_protection;
        uint64_t size = mapping ? mapping->address + mapping->size - block : 0;
        if (size > PIECE_SIZE) {
            size = PIECE_SIZE;
        }
        OVERLAPPED overlapped = {0};
        uint64_t offset = mapping ? mapping->file_offset + (block - mapping->address) : 0;
        overlapped.Offset = (DWORD)offset;
        overlapped.OffsetHigh = (DWORD)(offset >> 32);
        if (!mapping || g_full_cache_files[mapping->file] == INVALID_HANDLE_VALUE ||
            !g_full_cache_files[mapping->file] ||
            !ReadFile(g_full_cache_files[mapping->file], piece, (DWORD)size, &bytes_read, &overlapped) ||
            bytes_read != size) {
            ok = 0;
        } else {
            VirtualProtect(runtime, size, PAGE_WRITECOPY, &old_protection);
            memcpy(runtime, piece, size);
            long counts[4] = {0};
            long low = 0, high = g_patch_count;
            while (low < high) {
                long k = (low + high) / 2;
                if (g_patches[k].addr < block) {
                    low = k + 1;
                } else {
                    high = k;
                }
            }
            for (; low < g_patch_count && g_patches[low].addr < block + size; low++) {
                apply_patch(&g_patches[low], counts);
            }
            if (!VirtualProtect(runtime, size, PAGE_EXECUTE_WRITECOPY, &old_protection)) {
                ok = 0;
            }
            FlushInstructionCache(GetCurrentProcess(), runtime, size);
            g_filled_gaps[piece_index / 8] |= (uint8_t)(1 << (piece_index % 8));
            fresh = InterlockedIncrement(&g_gaps_filled);
            char path[MAX_PATH];
            if (GetEnvironmentVariableA("ROBLOX_LIST_FETCHED_CODE", path, sizeof path)) {
                FILE *file = fopen(path, "a");
                if (file) {
                    fprintf(file, "%#llx\n", (unsigned long long)block);
                    fclose(file);
                }
            }
        }
        free(piece);
    }
    ReleaseSRWLockExclusive(&g_gap_lock);
    if (fresh && fresh <= 400) {
        LOG_INFO("trimmed cache: fetched %#llx (%s)", (unsigned long long)block, find_gap_owner(original_address));
    }
    if (!ok) {
        stop_with_error(
            "A piece of the Mac files that was left out to save space is needed:\n%s, %#llx\n\nPut the full \"dyld\" "
            "folder back next to the small one.",
            find_gap_owner(original_address), (unsigned long long)original_address);
    }
    return 1;
}

static DWORD WINAPI used_pages_thread(LPVOID context) {
    K32EmptyWorkingSet(GetCurrentProcess());
    uint8_t *seen = calloc(g_cache_size / PIECE_SIZE + 1, 1);
    PSAPI_WORKING_SET_EX_INFORMATION *page_info = malloc(16384 * sizeof *page_info);
    int known = 0;
    for (;;) {
        Sleep(4000);
        int total = 0;
        for (int i = 0; i < g_mapping_count; i++) {
            if (g_mappings[i].protection & 4) {
                for (uint64_t object = 0; object < g_mappings[i].size;) {
                    int count = 0;
                    uint64_t start_offset = g_mappings[i].address - g_cache_original_base + object;
                    for (; count < 16384 && object < g_mappings[i].size; count++, object += 4096) {
                        page_info[count].VirtualAddress = g_cache_base + start_offset + count * 4096ull;
                    }
                    if (K32QueryWorkingSetEx(GetCurrentProcess(), page_info, count * sizeof *page_info)) {
                        for (int k = 0; k < count; k++) {
                            if (page_info[k].VirtualAttributes.Valid) {
                                seen[(start_offset + k * 4096ull) / PIECE_SIZE] = 1;
                            }
                        }
                    }
                }
            }
        }
        for (uint64_t i = 0; i < g_cache_size / PIECE_SIZE; i++) {
            total += seen[i];
        }
        if (total == known) {
            continue;
        }
        known = total;
        FILE *file = fopen((char *)context, "w");
        if (file) {
            for (uint64_t i = 0; i < g_cache_size / PIECE_SIZE; i++) {
                if (seen[i]) {
                    fprintf(file, "%#llx\n", (unsigned long long)(g_cache_original_base + i * PIECE_SIZE));
                }
            }
            fclose(file);
        }
        LOG_INFO("pages: %d pieces of code used (%d MB)", total, total / 16);
    }
    return 0;
}

void record_used_cache_pages(void) {
    static char path[MAX_PATH];
    if (GetEnvironmentVariableA("ROBLOX_LIST_USED_CODE", path, sizeof path)) {
        CloseHandle(CreateThread(0, 0, used_pages_thread, path, 0, 0));
    }
}
