#include "common.h"
#include "functions.h"
#include "kernel.h"

#define ARENA_BASE 0x200000000000ull
#define ARENA_SIZE 0x10000000000ull
#define PAGE_SIZE_BYTES GUEST_PAGE
#define EAGER_LIMIT 0x20000000ull
#define PAGE_START(a) ((a) & ~(PAGE_SIZE_BYTES - 1))
#define PAGE_ROUND_UP(a) (((a) + PAGE_SIZE_BYTES - 1) & ~(PAGE_SIZE_BYTES - 1))

typedef struct {
    uint64_t start, end;
    int protection;
} MemoryRange;

static MemoryRange *g_ranges;
static size_t g_range_count, g_range_capacity;
static uint64_t g_next_address = ARENA_BASE;
static SRWLOCK g_memory_lock = SRWLOCK_INIT;

void start_memory(void) {
    if (VirtualAlloc((void *)ARENA_BASE, ARENA_SIZE, MEM_RESERVE, PAGE_NOACCESS) != (void *)ARENA_BASE) {
        stop_with_error("cannot reserve the macOS VM arena at %#llx (%lu)", ARENA_BASE, GetLastError());
    }
}

static inline int is_in_arena(uint64_t address, uint64_t length) {
    return address >= ARENA_BASE && length <= ARENA_SIZE && address + length <= ARENA_BASE + ARENA_SIZE;
}

int vm_is_mac_memory(uint64_t address) {
    return is_in_arena(address, 1);
}

static size_t find_range_index(uint64_t address) {
    size_t low = 0, high = g_range_count;
    while (low < high) {
        size_t size = (low + high) / 2;
        if (g_ranges[size].end <= address) {
            low = size + 1;
        } else {
            high = size;
        }
    }
    return low;
}

static int range_overlaps(uint64_t address, uint64_t length) {
    size_t i = find_range_index(address);
    return i < g_range_count && g_ranges[i].start < address + length;
}

static void insert_range(size_t i, MemoryRange range) {
    if (g_range_count == g_range_capacity) {
        g_range_capacity = g_range_capacity ? g_range_capacity * 2 : 4096;
        g_ranges = realloc(g_ranges, g_range_capacity * sizeof(MemoryRange));
        if (!g_ranges) {
            stop_with_error("out of memory");
        }
    }
    memmove(g_ranges + i + 1, g_ranges + i, (g_range_count - i) * sizeof(MemoryRange));
    g_ranges[i] = range;
    g_range_count++;
}

static void remove_range(size_t i) {
    memmove(g_ranges + i, g_ranges + i + 1, (g_range_count - i - 1) * sizeof(MemoryRange));
    g_range_count--;
}

static void merge_range(size_t i) {
    if (i + 1 < g_range_count && g_ranges[i].end == g_ranges[i + 1].start &&
        g_ranges[i].protection == g_ranges[i + 1].protection) {
        g_ranges[i].end = g_ranges[i + 1].end;
        remove_range(i + 1);
    }
}

static void split_range(uint64_t address) {
    size_t i = find_range_index(address);
    if (i < g_range_count && g_ranges[i].start < address) {
        MemoryRange range = g_ranges[i];
        g_ranges[i].end = address;
        range.start = address;
        insert_range(i + 1, range);
    }
}

static void mark_used(uint64_t address, uint64_t length, int protection) {
    size_t i = find_range_index(address);
    insert_range(i, (MemoryRange){address, address + length, protection});
    merge_range(i);
    if (i) {
        merge_range(i - 1);
    }
}

static void mark_free(uint64_t address, uint64_t length) {
    split_range(address);
    split_range(address + length);
    size_t i = find_range_index(address), j = i;
    while (j < g_range_count && g_ranges[j].end <= address + length) {
        j++;
    }
    memmove(g_ranges + i, g_ranges + j, (g_range_count - j) * sizeof(MemoryRange));
    g_range_count -= j - i;
}

static uint64_t find_free_range(uint64_t length, uint64_t align) {
    for (int pass = 0; pass < 2; pass++) {
        uint64_t address = ((pass ? ARENA_BASE : g_next_address) + align - 1) & ~(align - 1);
        size_t i = find_range_index(address);
        while (address + length <= ARENA_BASE + ARENA_SIZE) {
            if (i >= g_range_count || g_ranges[i].start >= address + length) {
                g_next_address = address + length;
                return address;
            }
            address = (g_ranges[i].end + align - 1) & ~(align - 1);
            while (i < g_range_count && g_ranges[i].end <= address) {
                i++;
            }
        }
    }
    return 0;
}

static DWORD windows_protection(int protection) {
    switch (protection & 7) {
        case 0:
            return PAGE_NOACCESS;
        case 1:
            return PAGE_READONLY;
        case 2:
        case 3:
            return PAGE_READWRITE;
        case 4:
        case 5:
            return PAGE_EXECUTE_READ;
        default:
            return PAGE_EXECUTE_READWRITE;
    }
}

uint64_t vm_map(uint64_t addr, uint64_t length, int protection, int fixed, int overwrite, uint64_t align, int *err) {
    length = PAGE_ROUND_UP(length);
    protection &= 7;
    if (!length) {
        *err = MAC_EINVAL;
        return 0;
    }
    if (length > ARENA_SIZE) {
        *err = MAC_ENOMEM;
        return 0;
    }
    if (align < PAGE_SIZE_BYTES) {
        align = PAGE_SIZE_BYTES;
    }
    AcquireSRWLockExclusive(&g_memory_lock);
    uint64_t address = 0;
    if (fixed) {
        address = PAGE_START(addr);
        if (!is_in_arena(address, length)) {
            void *mapped = NULL;
            if (length <= 0x10000000) {
                mapped = VirtualAlloc((void *)address, length, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
                if (!mapped && overwrite) {
                    DWORD old_protection;
                    MEMORY_BASIC_INFORMATION region_info;
                    int view = VirtualQuery((void *)address, &region_info, sizeof region_info) &&
                               region_info.Type == MEM_MAPPED;
                    if (view) {
                        mapped = VirtualProtect((void *)address, length, PAGE_WRITECOPY, &old_protection)
                                     ? (void *)address
                                     : NULL;
                        if (mapped) {
                            memset(mapped, 0, length);
                            if (protection != 3) {
                                VirtualProtect(mapped, length,
                                               protection & 2 ? PAGE_WRITECOPY : windows_protection(protection),
                                               &old_protection);
                            }
                        }
                        ReleaseSRWLockExclusive(&g_memory_lock);
                        if (!mapped) {
                            *err = MAC_ENOMEM;
                            return 0;
                        }
                        return address;
                    }
                    mapped = VirtualAlloc((void *)address, length, MEM_COMMIT, PAGE_READWRITE);
                    if (mapped && VirtualProtect(mapped, length, PAGE_READWRITE, &old_protection)) {
                        memset(mapped, 0, length);
                    } else {
                        mapped = NULL;
                    }
                }
                if (mapped && protection != 3) {
                    DWORD old_protection;
                    VirtualProtect(mapped, length, windows_protection(protection), &old_protection);
                }
            }
            ReleaseSRWLockExclusive(&g_memory_lock);
            if (!mapped) {
                *err = MAC_ENOMEM;
                return 0;
            }
            return address;
        }
        if (range_overlaps(address, length)) {
            if (!overwrite) {
                ReleaseSRWLockExclusive(&g_memory_lock);
                *err = MAC_ENOMEM;
                return 0;
            }
            mark_free(address, length);
            VirtualFree((void *)address, length, MEM_DECOMMIT);
        }
    } else {
        if (addr && is_in_arena(addr, length) && !(addr & (align - 1)) && !range_overlaps(addr, length)) {
            address = addr;
        }
        if (!address) {
            address = find_free_range(length, align);
        }
        if (!address) {
            ReleaseSRWLockExclusive(&g_memory_lock);
            *err = MAC_ENOMEM;
            return 0;
        }
    }
    if (protection && length <= EAGER_LIMIT &&
        !VirtualAlloc((void *)address, length, MEM_COMMIT, windows_protection(protection)) && length <= 0x1000000) {
        ReleaseSRWLockExclusive(&g_memory_lock);
        *err = MAC_ENOMEM;
        return 0;
    }
    mark_used(address, length, protection);
    ReleaseSRWLockExclusive(&g_memory_lock);
    return address;
}

int vm_fault(uint64_t address, int write) {
    if (!is_in_arena(address, 1)) {
        return 0;
    }
    int ok = 0;
    AcquireSRWLockExclusive(&g_memory_lock);
    size_t i = find_range_index(address);
    if (i < g_range_count && g_ranges[i].start <= address && g_ranges[i].protection &&
        (!write || (g_ranges[i].protection & 2))) {
        MEMORY_BASIC_INFORMATION region_info;
        if (VirtualQuery((void *)address, &region_info, sizeof region_info)) {
            if (region_info.State == MEM_RESERVE) {
                uint64_t low = address & ~0xFFFFull, high = low + 0x10000;
                uint64_t region_low = (uint64_t)region_info.BaseAddress,
                         region_high = region_low + region_info.RegionSize;
                if (low < g_ranges[i].start) {
                    low = g_ranges[i].start;
                }
                if (high > g_ranges[i].end) {
                    high = g_ranges[i].end;
                }
                if (low < region_low) {
                    low = region_low;
                }
                if (high > region_high) {
                    high = region_high;
                }
                ok = VirtualAlloc((void *)low, high - low, MEM_COMMIT, windows_protection(g_ranges[i].protection)) !=
                     NULL;
                if (!ok) {
                    LOG_ERROR("commit %#llx+%#llx prot %d failed (%lu)", (unsigned long long)low,
                              (unsigned long long)(high - low), g_ranges[i].protection, GetLastError());
                }
            } else {
                DWORD process_id = region_info.Protect & 0xFF;
                ok = process_id != PAGE_NOACCESS &&
                     (!write || process_id == PAGE_READWRITE || process_id == PAGE_EXECUTE_READWRITE);
            }
        }
    }
    ReleaseSRWLockExclusive(&g_memory_lock);
    return ok;
}

void vm_touch(uint64_t address, uint64_t length, int write) {
    if (!is_in_arena(address, 1)) {
        return;
    }
    for (uint64_t page_address = PAGE_START(address); page_address < address + length;) {
        MEMORY_BASIC_INFORMATION region_info;
        if (!VirtualQuery((void *)page_address, &region_info, sizeof region_info)) {
            return;
        }
        if (region_info.State == MEM_COMMIT) {
            page_address = (uint64_t)region_info.BaseAddress + region_info.RegionSize;
            continue;
        }
        if (!vm_fault(page_address, write)) {
            return;
        }
    }
}

static struct {
    uint64_t lo, hi;
} g_pinned[4096];

static int g_pinned_count;

void vm_pin(uint64_t address, uint64_t length) {
    AcquireSRWLockExclusive(&g_memory_lock);
    if (g_pinned_count < 4096) {
        g_pinned[g_pinned_count].lo = PAGE_START(address);
        g_pinned[g_pinned_count++].hi = PAGE_ROUND_UP(address + length);
    }
    ReleaseSRWLockExclusive(&g_memory_lock);
}

int vm_unmap(uint64_t address, uint64_t length) {
    uint64_t end_address = PAGE_ROUND_UP(address + length);
    address = PAGE_START(address);
    length = end_address - address;
    if (!length) {
        return 0;
    }
    for (int i = 0; i < g_pinned_count; i++) {
        if (address < g_pinned[i].hi && end_address > g_pinned[i].lo) {
            return 0;
        }
    }
    AcquireSRWLockExclusive(&g_memory_lock);
    if (is_in_arena(address, length)) {
        mark_free(address, length);
    }
    VirtualFree((void *)address, length, MEM_DECOMMIT);
    ReleaseSRWLockExclusive(&g_memory_lock);
    return 0;
}

int vm_protect(uint64_t address, uint64_t length, int protection) {
    uint64_t end_address = PAGE_ROUND_UP(address + length);
    address = PAGE_START(address);
    protection &= 7;
    AcquireSRWLockExclusive(&g_memory_lock);
    if (is_in_arena(address, end_address - address)) {
        split_range(address);
        split_range(end_address);
        for (size_t i = find_range_index(address); i < g_range_count && g_ranges[i].end <= end_address; i++) {
            g_ranges[i].protection = protection;
            if (protection && end_address - address <= EAGER_LIMIT) {
                VirtualAlloc((void *)g_ranges[i].start, g_ranges[i].end - g_ranges[i].start, MEM_COMMIT,
                             windows_protection(protection));
            }
        }
    }
    for (uint64_t page_address = address; page_address < end_address;) {
        MEMORY_BASIC_INFORMATION region_info;
        if (!VirtualQuery((void *)page_address, &region_info, sizeof region_info)) {
            break;
        }
        uint64_t region_end = (uint64_t)region_info.BaseAddress + region_info.RegionSize;
        if (region_end > end_address) {
            region_end = end_address;
        }
        if (region_info.State == MEM_COMMIT) {
            DWORD old_protection, want = windows_protection(protection);
            if (region_info.Type == MEM_MAPPED && want == PAGE_READWRITE) {
                want = PAGE_WRITECOPY;
            }
            if (region_info.Type == MEM_MAPPED && want == PAGE_EXECUTE_READWRITE) {
                want = PAGE_EXECUTE_WRITECOPY;
            }
            if (!VirtualProtect((void *)page_address, region_end - page_address, want, &old_protection)) {
                LOG_WARNING("VirtualProtect %#llx+%#llx prot %d failed (%lu)", (unsigned long long)page_address,
                            (unsigned long long)(region_end - page_address), protection, GetLastError());
            }
        }
        page_address = region_end;
    }
    ReleaseSRWLockExclusive(&g_memory_lock);
    return 0;
}

void vm_describe(uint64_t address) {
    if (!is_in_arena(address, 1)) {
        return;
    }
    MEMORY_BASIC_INFORMATION region_info = {0};
    VirtualQuery((void *)address, &region_info, sizeof region_info);
    size_t i = find_range_index(address);
    for (size_t k = i ? i - 1 : 0; k < i + 2 && k < g_range_count; k++) {
        LOG_ERROR("  map %#llx-%#llx prot %d%s", (unsigned long long)g_ranges[k].start,
                  (unsigned long long)g_ranges[k].end, g_ranges[k].protection,
                  g_ranges[k].start <= address && address < g_ranges[k].end ? "  <-- fault" : "");
    }
    LOG_ERROR("  host state %#lx protect %#lx", region_info.State, region_info.Protect);
}

int vm_is_mapped(uint64_t address) {
    MEMORY_BASIC_INFORMATION region_info;
    return VirtualQuery((void *)address, &region_info, sizeof region_info) && region_info.State == MEM_COMMIT &&
           !(region_info.Protect & (PAGE_NOACCESS | PAGE_GUARD));
}

int vm_region(uint64_t *address_inout, uint64_t *size, int *protection) {
    int found = 0;
    uint64_t search_address = *address_inout;
    AcquireSRWLockShared(&g_memory_lock);
    if (search_address < ARENA_BASE) {
        MEMORY_BASIC_INFORMATION region_info;
        while (search_address < ARENA_BASE && VirtualQuery((void *)search_address, &region_info, sizeof region_info)) {
            if (region_info.State == MEM_COMMIT) {
                DWORD bytes_written = region_info.Protect & 0xFF;
                *address_inout = (uint64_t)region_info.BaseAddress;
                *size = region_info.RegionSize;
                found = 1;
                *protection = bytes_written == PAGE_READONLY                                         ? 1
                              : (bytes_written == PAGE_READWRITE || bytes_written == PAGE_WRITECOPY) ? 3
                              : bytes_written == PAGE_NOACCESS                                       ? 0
                              : bytes_written >= 0x40                                                ? 7
                                                                                                     : 5;
                break;
            }
            search_address = (uint64_t)region_info.BaseAddress + region_info.RegionSize;
        }
    }
    if (!found) {
        size_t i = find_range_index(search_address);
        if (i < g_range_count) {
            *address_inout = g_ranges[i].start;
            *size = g_ranges[i].end - g_ranges[i].start;
            *protection = g_ranges[i].protection;
            found = 1;
        } else if (search_address <= (uint64_t)g_cache_base + g_cache_size) {
            *address_inout = search_address > (uint64_t)g_cache_base ? search_address : (uint64_t)g_cache_base;
            *size = (uint64_t)g_cache_base + g_cache_size - *address_inout;
            *protection = 5;
            found = *size != 0;
        }
    }
    ReleaseSRWLockShared(&g_memory_lock);
    return found;
}
