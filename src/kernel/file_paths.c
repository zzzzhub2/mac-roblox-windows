#include "common.h"
#include "functions.h"

char g_mac_root[MAX_PATH];

void mac_path_to_host(const char *mac_path, char *out, size_t size) {
    size_t root_length = strlen(g_mac_root);
    snprintf(out, size, "%s%s", g_mac_root, mac_path[0] == '/' ? mac_path : "/");
    if (mac_path[0] != '/') {
        strncat(out, mac_path, size - strlen(out) - 1);
    }
    for (char *text = out + root_length; *text; text++) {
        if (*text == '/') {
            *text = '\\';
        }
    }
}

typedef struct {
    const char *path, *target;
    uint64_t path_hash, folder_hash;
    size_t folder_length;
} SymbolicLink;

static SymbolicLink *g_links;
static int g_link_count;
static uint32_t *g_link_table;
static uint32_t g_link_mask;

static uint64_t hash_path(const char *text, size_t size) {
    uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < size; i++) {
        h = (h ^ (uint8_t)text[i]) * 1099511628211ull;
    }
    return h;
}

static int compare_by_folder(const void *data, const void *context) {
    uint64_t x = ((const SymbolicLink *)data)->folder_hash, y = ((const SymbolicLink *)context)->folder_hash;
    return x < y ? -1 : x > y;
}

void load_links(void) {
    char path[MAX_PATH];
    snprintf(path, sizeof path, "%s\\.links.tsv", g_mac_root);
    FILE *file = fopen(path, "rb");
    if (!file) {
        LOG_WARNING("no symlink table (%s)", path);
        return;
    }
    fseek(file, 0, SEEK_END);
    long count = ftell(file);
    fseek(file, 0, SEEK_SET);
    char *text = malloc(count + 1);
    count = (long)fread(text, 1, count, file);
    text[count] = 0;
    fclose(file);
    int capacity = 0;
    for (long i = 0; i < count; i++) {
        capacity += text[i] == '\n';
    }
    g_links = allocate(capacity + 1, sizeof *g_links);
    for (char *cursor = text; cursor && *cursor;) {
        char *position = strchr(cursor, '\n');
        if (position) {
            *position = 0;
        }
        char *end_text = strchr(cursor, '\t');
        if (end_text) {
            *end_text = 0;
            SymbolicLink *k = &g_links[g_link_count++];
            k->path = cursor;
            k->target = end_text + 1;
            k->folder_length = strlen(cursor);
            k->path_hash = hash_path(cursor, k->folder_length);
            k->folder_hash = hash_path(cursor, (size_t)(strrchr(cursor, '/') - cursor));
        }
        cursor = position ? position + 1 : NULL;
    }
    qsort(g_links, g_link_count, sizeof *g_links, compare_by_folder);
    g_link_mask = 1;
    while (g_link_mask < (uint32_t)g_link_count * 2) {
        g_link_mask *= 2;
    }
    g_link_table = allocate(g_link_mask, 4);
    g_link_mask--;
    for (int i = 0; i < g_link_count; i++) {
        uint32_t slot = (uint32_t)g_links[i].path_hash & g_link_mask;
        while (g_link_table[slot]) {
            slot = (slot + 1) & g_link_mask;
        }
        g_link_table[slot] = (uint32_t)i + 1;
    }
    LOG_INFO("%d symbolic links", g_link_count);
}

static const SymbolicLink *find_link(const char *text, size_t size, uint64_t h) {
    if (!g_link_count) {
        return NULL;
    }
    for (uint32_t slot = (uint32_t)h & g_link_mask; g_link_table[slot]; slot = (slot + 1) & g_link_mask) {
        const SymbolicLink *k = &g_links[g_link_table[slot] - 1];
        if (k->path_hash == h && k->folder_length == size && !memcmp(k->path, text, size)) {
            return k;
        }
    }
    return NULL;
}

const char *link_target(const char *path) {
    size_t size = strlen(path);
    const SymbolicLink *k = find_link(path, size, hash_path(path, size));
    return k ? k->target : NULL;
}

const char *next_link_in_folder(const char *folder, int *position) {
    size_t size = strlen(folder);
    if (size == 1) {
        size = 0;
    }
    uint64_t h = hash_path(folder, size);
    int low = 0, high = g_link_count;
    while (low < high) {
        int middle = (low + high) / 2;
        if (g_links[middle].folder_hash < h) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    low += (*position)++;
    return low < g_link_count && g_links[low].folder_hash == h ? g_links[low].path + size + 1 : NULL;
}

static void clean_path(char *out) {
    char *text = out;
    const char *name = out;
    while (*name) {
        while (*name == '/') {
            name++;
        }
        const char *part = name;
        while (*part && *part != '/') {
            part++;
        }
        size_t size = (size_t)(part - name);
        if (size == 0) {
            break;
        }
        if (size == 1 && name[0] == '.') {
            name = part;
            continue;
        }
        if (size == 2 && name[0] == '.' && name[1] == '.') {
            while (text > out && *--text != '/')
                ;
            name = part;
            continue;
        }
        *text++ = '/';
        memmove(text, name, size);
        text += size;
        name = part;
    }
    if (text == out) {
        *text++ = '/';
    }
    *text = 0;
}

void resolve_links(char *path, size_t capacity, int keep_last) {
    clean_path(path);
    for (int hops = 0; hops < 40; hops++) {
        uint64_t h = 1469598103934665603ull;
        const SymbolicLink *k = NULL;
        size_t i;
        for (i = 0; path[i]; i++) {
            h = (h ^ (uint8_t)path[i]) * 1099511628211ull;
            if (path[i + 1] == '/' || (!path[i + 1] && !keep_last)) {
                if ((k = find_link(path, i + 1, h))) {
                    break;
                }
            }
        }
        if (!k) {
            return;
        }
        char combined[2048];
        const char *rest = path + i + 1;
        if (k->target[0] == '/') {
            snprintf(combined, sizeof combined, "%s%s", k->target, rest);
        } else {
            const char *slash = strrchr(k->path, '/');
            snprintf(combined, sizeof combined, "%.*s%s%s", (int)(slash - k->path + 1), k->path, k->target, rest);
        }
        snprintf(path, capacity, "%s", combined);
        if (!strncmp(path, "/private/", 9)) {
            memmove(path, path + 8, strlen(path + 8) + 1);
        }
        clean_path(path);
    }
}
