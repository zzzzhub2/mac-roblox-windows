#include "common.h"
#include "functions.h"

MacImage *g_loaded_head, *g_loaded_tail;
int g_loaded_count;

void parse_image(MacImage *image) {
    mach_header_64 *mach_header = (mach_header_64 *)image->header;
    if (mach_header->magic != MH_MAGIC_64) {
        stop_with_error("bad mach header for %s at %p", image->path, image->header);
    }
    uint8_t *command_bytes = image->header + sizeof *mach_header;
    uint64_t le_vm = 0, le_fo = 0;
    int have_le = 0;
    uint32_t trie_off = 0, trie_size = 0;
    int ndeps = 0;
    uint8_t *bytes = command_bytes;
    for (uint32_t i = 0; i < mach_header->ncmds; i++) {
        load_command *command = (load_command *)bytes;
        switch (command->cmd) {
            case LC_LOAD_DYLIB:
            case LC_LOAD_WEAK_DYLIB:
            case LC_REEXPORT_DYLIB:
            case LC_LOAD_UPWARD_DYLIB:
            case LC_LAZY_LOAD_DYLIB:
                ndeps++;
                break;
            case LC_SEGMENT_64: {
                segment_command_64 *segment = (segment_command_64 *)command;
                if (!strncmp(segment->segname, "__LINKEDIT", 16)) {
                    le_vm = segment->vmaddr;
                    le_fo = segment->fileoff;
                    have_le = 1;
                }
                if (strncmp(segment->segname, "__PAGEZERO", 16)) {
                    uint8_t *low = (uint8_t *)(segment->vmaddr + image->offset), *high = low + segment->vmsize;
                    if (!image->vm_lo || low < image->vm_lo) {
                        image->vm_lo = low;
                    }
                    if (high > image->vm_hi) {
                        image->vm_hi = high;
                    }
                }
                break;
            }
            case LC_DYLD_EXPORTS_TRIE: {
                linkedit_data_command *linkedit = (void *)command;
                trie_off = linkedit->dataoff;
                trie_size = linkedit->datasize;
                break;
            }
            case LC_DYLD_INFO:
            case LC_DYLD_INFO_ONLY: {
                dyld_info_command *dyld_info = (void *)command;
                if (!trie_size && dyld_info->export_size) {
                    trie_off = dyld_info->export_off;
                    trie_size = dyld_info->export_size;
                }
                break;
            }
        }
        bytes += command->cmdsize;
    }
    if (have_le) {
        image->linkedit_base = (uint8_t *)(le_vm + image->offset - le_fo);
    }
    if (trie_size && have_le) {
        image->trie = image->linkedit_base + trie_off;
        image->trie_size = trie_size;
    }
    image->dependency_count = ndeps;
    image->dependency_paths = allocate(ndeps + 1, sizeof(char *));
    image->dependencies = allocate(ndeps + 1, sizeof(MacImage *));
    image->dependency_kinds = allocate(ndeps + 1, 1);
    int k = 0;
    bytes = command_bytes;
    for (uint32_t i = 0; i < mach_header->ncmds; i++) {
        load_command *command = (load_command *)bytes;
        if (command->cmd == LC_LOAD_DYLIB || command->cmd == LC_LOAD_WEAK_DYLIB || command->cmd == LC_REEXPORT_DYLIB ||
            command->cmd == LC_LOAD_UPWARD_DYLIB || command->cmd == LC_LAZY_LOAD_DYLIB) {
            dylib_command *dylib = (dylib_command *)command;
            image->dependency_paths[k] = (char *)command + dylib->name_off;
            image->dependency_kinds[k] = command->cmd == LC_LOAD_WEAK_DYLIB     ? DEP_WEAK
                                         : command->cmd == LC_REEXPORT_DYLIB    ? DEP_REEXPORT
                                         : command->cmd == LC_LOAD_UPWARD_DYLIB ? DEP_UPWARD
                                                                                : DEP_NORMAL;
            k++;
        }
        bytes += command->cmdsize;
    }
}

MacImage *get_image_dependency(MacImage *image, int ordinal1) {
    int i = ordinal1 - 1;
    if (i < 0 || i >= image->dependency_count) {
        return NULL;
    }
    if (!image->dependencies[i]) {
        const char *path = image->dependency_paths[i];
        MacImage *other_image = NULL;
        if (path[0] == '@') {
            other_image = find_disk_library(image, path);
        } else {
            other_image = cache_image_by_path(path);
        }
        if (!other_image && image->dependency_kinds[i] != DEP_WEAK) {
            LOG_WARNING("%s: dependency %s not found", image->path, path);
        }
        image->dependencies[i] = other_image;
    }
    return image->dependencies[i];
}

#define EXPORT_KIND_MASK 0x03
#define EXPORT_KIND_THREAD_LOCAL 0x01
#define EXPORT_KIND_ABSOLUTE 0x02
#define EXPORT_REEXPORT 0x08
#define EXPORT_STUB_AND_RESOLVER 0x10

uint64_t find_symbol(MacImage *image, const char *name, int depth, MacImage **found_in) {
    if (!image || depth > 12) {
        return 0;
    }
    if (image->trie) {
        const uint8_t *end = image->trie + image->trie_size;
        const uint8_t *bytes = find_in_trie(image->trie, end, name);
        if (bytes) {
            uint64_t flags = read_unsigned_leb(&bytes, end);
            if (flags & EXPORT_REEXPORT) {
                uint64_t ordinal = read_unsigned_leb(&bytes, end);
                const char *imported_name = (const char *)bytes;
                if (!*imported_name) {
                    imported_name = name;
                }
                return find_symbol(get_image_dependency(image, (int)ordinal), imported_name, depth + 1, found_in);
            }
            uint64_t offset = read_unsigned_leb(&bytes, end);
            if (found_in) {
                *found_in = image;
            }
            if ((flags & EXPORT_KIND_MASK) == EXPORT_KIND_ABSOLUTE) {
                return offset;
            }

            return (uint64_t)image->header + offset;
        }
    }
    for (int i = 0; i < image->dependency_count; i++) {
        if (image->dependency_kinds[i] != DEP_REEXPORT) {
            continue;
        }
        uint64_t value = find_symbol(get_image_dependency(image, i + 1), name, depth + 1, found_in);
        if (value) {
            return value;
        }
    }
    return 0;
}

void mark_image_loaded(MacImage *image) {
    if (image->loaded) {
        return;
    }
    image->loaded = 1;
    if (g_loaded_tail) {
        g_loaded_tail->next_loaded = image;
    } else {
        g_loaded_head = image;
    }
    g_loaded_tail = image;
    g_loaded_count++;
}

static int image_contains(MacImage *image, const uint8_t *address) {
    if (address < image->vm_lo || address >= image->vm_hi) {
        return 0;
    }
    mach_header_64 *mach_header = (mach_header_64 *)image->header;
    uint8_t *bytes = image->header + sizeof *mach_header;
    for (uint32_t i = 0; i < mach_header->ncmds; i++) {
        segment_command_64 *segment = (segment_command_64 *)bytes;
        if (segment->cmd == LC_SEGMENT_64 && strncmp(segment->segname, "__LINKEDIT", 16) &&
            strncmp(segment->segname, "__PAGEZERO", 16)) {
            uint8_t *low = (uint8_t *)(segment->vmaddr + image->offset);
            if (address >= low && address < low + segment->vmsize) {
                return 1;
            }
        }
        bytes += segment->cmdsize;
    }
    return 0;
}

MacImage *find_image_at(const void *addr) {
    const uint8_t *address = addr;
    for (MacImage *image = g_loaded_head; image; image = image->next_loaded) {
        if (image_contains(image, address)) {
            return image;
        }
    }
    if (cache_contains(addr)) {
        for (int i = 0; i < cache_image_count(); i++) {
            MacImage *image = cache_image_by_index(i);
            if (image_contains(image, address)) {
                return image;
            }
        }
    }
    return NULL;
}

typedef struct {
    uint64_t addr;
    const char *name;
} ExportedSymbol;

static void collect_exports(const uint8_t *start, const uint8_t *node, const uint8_t *end, char *buffer,
                            int length_value, uint64_t base, uint64_t target, ExportedSymbol *best) {
    const uint8_t *bytes = node;
    uint64_t term = read_unsigned_leb(&bytes, end);
    if (term) {
        const uint8_t *cursor = bytes;
        uint64_t flags = read_unsigned_leb(&cursor, end);
        if (!(flags & EXPORT_REEXPORT) && (flags & EXPORT_KIND_MASK) != EXPORT_KIND_ABSOLUTE) {
            uint64_t address = base + read_unsigned_leb(&cursor, end);
            if (address <= target && address > best->addr) {
                best->addr = address;
                buffer[length_value] = 0;
                best->name = copy_string(buffer);
            }
        }
    }
    const uint8_t *child = bytes + term;
    if (child >= end) {
        return;
    }
    uint8_t edge_count = *child++;
    for (uint8_t i = 0; i < edge_count; i++) {
        const char *edge = (const char *)child;
        size_t length = strlen(edge);
        child += length + 1;
        uint64_t offset = read_unsigned_leb(&child, end);
        if (length_value + length < 1023) {
            memcpy(buffer + length_value, edge, length);
            collect_exports(start, start + offset, end, buffer, (int)(length_value + length), base, target, best);
        }
    }
}

const char *describe_address(uint64_t addr, char *out, size_t size) {
    MacImage *image = find_image_at((void *)addr);
    if (!image) {
        snprintf(out, size, "%#llx", (unsigned long long)addr);
        return out;
    }
    const char *base = strrchr(image->path, '/');
    base = base ? base + 1 : image->path;
    ExportedSymbol best = {0, NULL};
    if (image->trie) {
        char text[1024];
        collect_exports(image->trie, image->trie, image->trie + image->trie_size, text, 0, (uint64_t)image->header,
                        addr, &best);
    }
    unsigned long long original_address = (unsigned long long)(addr - image->offset);
    if (best.name) {
        snprintf(out, size, "%s`%s+%#llx [%#llx]", base, best.name, (unsigned long long)(addr - best.addr),
                 original_address);
    } else {
        snprintf(out, size, "%s+%#llx [%#llx]", base, (unsigned long long)(addr - (uint64_t)image->header),
                 original_address);
    }
    return out;
}
