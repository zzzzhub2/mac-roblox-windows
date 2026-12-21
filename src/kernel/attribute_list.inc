typedef struct {
    uint16_t count, res;
    uint32_t cmn, vol, dir, file, ext;
} AttributeList;

typedef struct {
    uint8_t fix[1024];
    uint32_t nf;
    uint8_t var[4096];
    uint32_t nv;

    struct {
        uint32_t at, off;
    } ref[8];

    int nref;
} AttributeWriter;

static void write_bytes(AttributeWriter *writer, const void *data, uint32_t count) {
    memcpy(writer->fix + writer->nf, data, count);
    writer->nf += count;
}

static void write_u32(AttributeWriter *writer, uint32_t value) {
    write_bytes(writer, &value, 4);
}

static void write_u64(AttributeWriter *writer, uint64_t value) {
    write_bytes(writer, &value, 8);
}

static void write_zeros(AttributeWriter *writer, uint32_t count) {
    memset(writer->fix + writer->nf, 0, count);
    writer->nf += count;
}

static void write_name(AttributeWriter *writer, const char *text) {
    uint32_t count = (uint32_t)strlen(text) + 1, name_reference[2] = {0, count};
    writer->ref[writer->nref].at = writer->nf;
    writer->ref[writer->nref++].off = writer->nv;
    write_bytes(writer, name_reference, 8);
    memcpy(writer->var + writer->nv, text, count);
    writer->nv = (writer->nv + count + 3) & ~3u;
}

static int64_t pack_attributes(const char *path, const mac_stat64 *info, const AttributeList *wanted, uint8_t *buffer,
                               uint64_t size, uint64_t options, int bulk) {
    AttributeWriter *writer = calloc(1, sizeof *writer);
    int is_folder = (info->st_mode & 0170000) == 0040000;
    const char *name = strrchr(path, '/');
    name = name && name[1] ? name + 1 : "Macintosh HD";
    uint64_t parent = 2;
    {
        char parent_path[1024];
        snprintf(parent_path, sizeof parent_path, "%s", path);
        char *text = strrchr(parent_path, '/');
        if (text && text != parent_path) {
            *text = 0;
            parent = file_number(parent_path);
        }
    }
    uint32_t common_attributes = wanted->cmn;
    write_u32(writer, 0);
    if (common_attributes & 0x80000000u) {
        uint32_t returned_attributes[5] = {common_attributes & ~0x80000000u, wanted->vol, is_folder ? wanted->dir : 0, is_folder ? 0 : wanted->file,
                         (options & 0x20) ? wanted->ext : 0};
        returned_attributes[0] |= 0x80000000u;
        if (!bulk) {
            returned_attributes[0] &= ~0x20000000u;
        }
        write_bytes(writer, returned_attributes, 20);
    }
    if (bulk && (common_attributes & 0x20000000u)) {
        write_u32(writer, 0);
    }
    if (common_attributes & 0x1) {
        write_name(writer, name);
    }
    if (common_attributes & 0x2) {
        write_u32(writer, (uint32_t)info->st_dev);
    }
    if (common_attributes & 0x4) {
        write_u32(writer, (uint32_t)info->st_dev);
        write_u32(writer, 0x1a);
    }
    if (common_attributes & 0x8) {
        write_u32(writer, is_folder ? 2 : (info->st_mode & 0170000) == 0120000 ? 5 : 1);
    }
    if (common_attributes & 0x10) {
        write_u32(writer, 0x1a);
    }
    if (common_attributes & 0x20) {
        write_u64(writer, info->st_ino);
    }
    if (common_attributes & 0x40) {
        write_u64(writer, info->st_ino);
    }
    if (common_attributes & 0x80) {
        write_u64(writer, parent);
    }
    if (common_attributes & 0x100) {
        write_u32(writer, 0x7e);
    }
    if (common_attributes & 0x200) {
        write_u64(writer, (uint64_t)info->btime);
        write_u64(writer, (uint64_t)info->btime_ns);
    }
    if (common_attributes & 0x400) {
        write_u64(writer, (uint64_t)info->mtime);
        write_u64(writer, (uint64_t)info->mtime_ns);
    }
    if (common_attributes & 0x800) {
        write_u64(writer, (uint64_t)info->ctime);
        write_u64(writer, (uint64_t)info->ctime_ns);
    }
    if (common_attributes & 0x1000) {
        write_u64(writer, (uint64_t)info->atime);
        write_u64(writer, (uint64_t)info->atime_ns);
    }
    if (common_attributes & 0x2000) {
        write_zeros(writer, 16);
    }
    if (common_attributes & 0x4000) {
        write_zeros(writer, 32);
    }
    if (common_attributes & 0x8000) {
        write_u32(writer, info->st_uid);
    }
    if (common_attributes & 0x10000) {
        write_u32(writer, info->st_gid);
    }
    if (common_attributes & 0x20000) {
        write_u32(writer, info->st_mode);
    }
    if (common_attributes & 0x40000) {
        write_u32(writer, 0);
    }
    if (common_attributes & 0x80000) {
        write_u32(writer, 1);
    }
    if (common_attributes & 0x100000) {
        write_u32(writer, 0);
    }
    if (common_attributes & 0x200000) {
        write_u32(writer, is_folder ? 7 : 6);
    }
    if (common_attributes & 0x400000) {
        write_zeros(writer, 8);
    }
    if (common_attributes & 0x800000) {
        write_zeros(writer, 16);
    }
    if (common_attributes & 0x1000000) {
        write_zeros(writer, 16);
    }
    if (common_attributes & 0x2000000) {
        write_u64(writer, info->st_ino);
    }
    if (common_attributes & 0x4000000) {
        write_u64(writer, parent);
    }
    if (common_attributes & 0x8000000) {
        write_name(writer, path);
    }
    if (common_attributes & 0x10000000) {
        write_u64(writer, (uint64_t)info->btime);
        write_u64(writer, (uint64_t)info->btime_ns);
    }
    if (common_attributes & 0x40000000) {
        write_u32(writer, 0);
    }
    uint32_t value = wanted->vol;
    if (value) {
        if (value & 0x1) {
            write_u32(writer, 0x1a);
        }
        if (value & 0x2) {
            write_u32(writer, 0x482b);
        }
        if (value & 0x4) {
            write_u64(writer, 1024000000000ull);
        }
        if (value & 0x8) {
            write_u64(writer, 400000000000ull);
        }
        if (value & 0x10) {
            write_u64(writer, 400000000000ull);
        }
        if (value & 0x20) {
            write_u64(writer, 4096);
        }
        if (value & 0x40) {
            write_u64(writer, 4096);
        }
        if (value & 0x80) {
            write_u32(writer, 1048576);
        }
        if (value & 0x100) {
            write_u32(writer, 1000000);
        }
        if (value & 0x200) {
            write_u32(writer, 900000);
        }
        if (value & 0x400) {
            write_u32(writer, 100000);
        }
        if (value & 0x800) {
            write_u32(writer, 0xFFFFFFFE);
        }
        if (value & 0x1000) {
            write_name(writer, "/");
        }
        if (value & 0x2000) {
            write_name(writer, "Macintosh HD");
        }
        if (value & 0x4000) {
            write_u32(writer, 0x0480d000);
        }
        if (value & 0x8000) {
            write_name(writer, "/dev/disk1s1");
        }
        if (value & 0x10000) {
            write_u64(writer, 0);
        }
        if (value &
            0x20000) {
            uint32_t volume_capabilities[8] = {
                0x1 | 0x40 | 0x200 | 0x800 | 0x400 | 0x10000, 0x10 | 0x40, 0, 0, 0x000fffff, 0x0001ffff, 0, 0};
            write_bytes(writer, volume_capabilities, 32);
        }
        if (value & 0x40000) {
            static const uint8_t volume_uuid[16] = {0x7A, 0x11, 0x5C, 0x2E, 0x90, 0x42, 0x4B, 0x6D, 0x8F, 1, 2, 3, 4, 5, 6, 7};
            write_bytes(writer, volume_uuid, 16);
        }
        if (value & 0x800000) {
            write_u64(writer, 600000000000ull);
        }
        if (value & 0x40000000) {
            uint32_t attribute_set[5] = {0xffffffff, 0x4085ffff, 0x3f, 0x37bf, 0};
            write_bytes(writer, attribute_set, 20);
            write_bytes(writer, attribute_set, 20);
        }
    }
    if (is_folder) {
        uint32_t directory_attributes = wanted->dir;
        if (directory_attributes & 0x1) {
            write_u32(writer, 2);
        }
        if (directory_attributes & 0x2) {
            write_u32(writer, 1);
        }
        if (directory_attributes & 0x4) {
            write_u32(writer, !strcmp(path, "/") ? 1 : 0);
        }
        if (directory_attributes & 0x8) {
            write_u64(writer, 0);
        }
        if (directory_attributes & 0x10) {
            write_u32(writer, 4096);
        }
        if (directory_attributes & 0x20) {
            write_u64(writer, 0);
        }
    } else {
        uint32_t file_attributes = wanted->file;
        uint64_t file_size = (uint64_t)info->st_size, allocated_size = (file_size + 4095) & ~4095ull;
        if (file_attributes & 0x1) {
            write_u32(writer, 1);
        }
        if (file_attributes & 0x2) {
            write_u64(writer, file_size);
        }
        if (file_attributes & 0x4) {
            write_u64(writer, allocated_size);
        }
        if (file_attributes & 0x8) {
            write_u32(writer, 4096);
        }
        if (file_attributes & 0x20) {
            write_u32(writer, 0);
        }
        if (file_attributes & 0x200) {
            write_u64(writer, file_size);
        }
        if (file_attributes & 0x400) {
            write_u64(writer, allocated_size);
        }
        if (file_attributes & 0x1000) {
            write_u64(writer, 0);
        }
        if (file_attributes & 0x2000) {
            write_u64(writer, 0);
        }
    }
    if (options & 0x20) {
        uint32_t x = wanted->ext;
        if (x & 0x4) {
            write_name(writer, path[0] == '/' ? path + 1 : path);
        }
        if (x & 0x8) {
            write_u64(writer, (uint64_t)info->st_size);
        }
        if (x & 0x10) {
            write_u64(writer, info->st_ino);
        }
        if (x & 0x20) {
            write_name(writer, path);
        }
        if (x & 0x40) {
            write_u32(writer, (uint32_t)info->st_dev);
        }
        if (x & 0x80) {
            write_u32(writer, (uint32_t)info->st_dev);
            write_u32(writer, 0x1a);
        }
        if (x & 0x100) {
            write_u64(writer, info->st_ino);
        }
        if (x & 0x200) {
            write_u64(writer, 0);
        }
        if (x & 0x400) {
            write_u64(writer, 1);
        }
    }
    for (int i = 0; i < writer->nref; i++) {
        int32_t directory_attributes = (int32_t)(writer->nf + writer->ref[i].off - writer->ref[i].at);
        memcpy(writer->fix + writer->ref[i].at, &directory_attributes, 4);
    }
    uint32_t total = writer->nf + writer->nv;
    if (bulk) {
        total = (total + 7) & ~7u;
    }
    uint32_t copy = total < size ? total : (uint32_t)size;
    uint32_t returned_size = (options & 4) || bulk ? total : copy;
    memcpy(writer->fix, &returned_size, 4);
    int64_t result = total;
    if (bulk && total > size) {
        result = -MAC_ERANGE;
    } else {
        memset(buffer, 0, copy);
        memcpy(buffer, writer->fix, copy < writer->nf ? copy : writer->nf);
        if (copy > writer->nf) {
            memcpy(buffer + writer->nf, writer->var, copy - writer->nf < writer->nv ? copy - writer->nf : writer->nv);
        }
    }
    free(writer);
    return result;
}

static int64_t mac_getattrlist(const char *path, int dirfd, const AttributeList *wanted, void *buffer, uint64_t size,
                               uint64_t options) {
    char mac_file[1024];
    resolve_mac_path_or_link(path, dirfd, mac_file, sizeof mac_file, options & 1);
    mac_stat64 info;
    g_no_follow = options & 1;
    int64_t value = mac_stat_path(-1, mac_file, &info);
    g_no_follow = 0;
    if (value < 0) {
        return value;
    }
    value = pack_attributes(mac_file, &info, wanted, buffer, size, options, 0);
    if (g_log_level >= LEVEL_TRACE) {
        MacThread *thread = current_thread();
        (void)thread;
        LOG_TRACE("  attrs cmn %#x vol %#x dir %#x file %#x ext %#x size %llu opts %#llx -> %lld", wanted->cmn, wanted->vol,
              wanted->dir, wanted->file, wanted->ext, (unsigned long long)size, (unsigned long long)options,
              (long long)value);
    }
    return value < 0 ? value : 0;
}

static int64_t mac_getattrlistbulk(int fd, const AttributeList *wanted, uint8_t *buffer, uint64_t size, uint64_t options) {
    MacFile *entry = fd_get(fd);
    if (!entry || entry->type != FD_DIR) {
        return -MAC_EBADF;
    }
    int count = 0;
    uint64_t used = 0;
    while (next_folder_entry(entry)) {
        char name[1024];
        WideCharToMultiByte(CP_UTF8, 0, entry->find_data.cFileName, -1, name, sizeof name, 0, 0);
        if (!strcmp(name, ".") || !strcmp(name, "..")) {
            entry->has_entry = 0;
            continue;
        }
        char mac_file[1024];
        resolve_mac_path_or_link(name, fd, mac_file, sizeof mac_file, 1);
        mac_stat64 info;
        g_no_follow = 1;
        int64_t stat_result = mac_stat_path(-1, mac_file, &info);
        g_no_follow = 0;
        if (stat_result < 0) {
            entry->has_entry = 0;
            continue;
        }
        int64_t value = pack_attributes(mac_file, &info, wanted, buffer + used, size - used, options, 1);
        if (value < 0) {
            return count ? count : value;
        }
        used += (uint64_t)value;
        count++;
        entry->has_entry = 0;
    }
    return count;
}
