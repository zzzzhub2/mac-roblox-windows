#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#include "kernel.h"
#include "functions.h"
#include <bcrypt.h>
#include <intrin.h>

extern char g_mac_root[MAX_PATH];
extern uint8_t *g_cache_base;
const char *g_mac_exe_path;
char **g_mac_argv;
int g_mac_argc;
char **g_mac_envp;

#include "app.h"
#include "mac_file.h"
#define MAX_FILES 4096
static MacFile g_open_files[MAX_FILES];
static SRWLOCK g_files_lock = SRWLOCK_INIT;
static char g_current_folder[1024] = "/";
static int g_umask = 022;

static int fd_allocate(int min) {
    AcquireSRWLockExclusive(&g_files_lock);
    for (int i = min; i < MAX_FILES; i++) {
        if (g_open_files[i].type == FD_FREE) {
            g_open_files[i].type = -1;
            ReleaseSRWLockExclusive(&g_files_lock);
            return i;
        }
    }
    ReleaseSRWLockExclusive(&g_files_lock);
    return -MAC_EMFILE;
}

int fd_create(int type) {
    int fd = fd_allocate(0);
    if (fd >= 0) {
        g_open_files[fd] = (MacFile){.type = type};
    }
    return fd;
}

MacFile *fd_get(int fd) {
    return (fd >= 0 && fd < MAX_FILES && g_open_files[fd].type > 0) ? &g_open_files[fd] : NULL;
}

int fd_get_kqueue(int fd) {
    MacFile *entry = fd_get(fd);
    return entry && entry->type == FD_KQUEUE ? entry->slot : -1;
}

static void open_standard_fds(void) {
    for (int i = 0; i < 3; i++) {
        g_open_files[i].type = FD_CONSOLE;
        g_open_files[i].slot = i;
        g_open_files[i].handle = GetStdHandle(i == 0   ? STD_INPUT_HANDLE
                                              : i == 1 ? STD_OUTPUT_HANDLE
                                                       : STD_ERROR_HANDLE);
    }
}

static int mac_errno_from_windows(DWORD error) {
    switch (error) {
        case ERROR_FILE_NOT_FOUND:
        case ERROR_PATH_NOT_FOUND:
        case ERROR_INVALID_NAME:
        case ERROR_BAD_PATHNAME:
            return MAC_ENOENT;
        case ERROR_ACCESS_DENIED:
        case ERROR_SHARING_VIOLATION:
        case ERROR_LOCK_VIOLATION:
            return MAC_EACCES;
        case ERROR_FILE_EXISTS:
        case ERROR_ALREADY_EXISTS:
            return MAC_EEXIST;
        case ERROR_DIR_NOT_EMPTY:
            return MAC_ENOTEMPTY;
        case ERROR_DIRECTORY:
            return MAC_ENOTDIR;
        case ERROR_DISK_FULL:
            return MAC_ENOSPC;
        case ERROR_INVALID_HANDLE:
            return MAC_EBADF;
        case ERROR_NOT_ENOUGH_MEMORY:
        case ERROR_OUTOFMEMORY:
            return MAC_ENOMEM;
        case ERROR_BROKEN_PIPE:
            return MAC_EPIPE;
        case ERROR_FILENAME_EXCED_RANGE:
            return MAC_ENAMETOOLONG;
    }
    return MAC_EIO;
}

static void resolve_mac_path_or_link(const char *text, int dirfd, char *out, size_t size, int keep_last) {
    if (!text) {
        text = "/.nowhere/null";
    }
    if (text[0] == '/') {
        snprintf(out, size, "%s", text);
    } else {
        const char *base = g_current_folder;
        MacFile *entry = dirfd >= 0 ? fd_get(dirfd) : NULL;
        if (entry && entry->mac_path) {
            base = entry->mac_path;
        }
        snprintf(out, size, "%s/%s", base, text);
    }

    if (!strncmp(out, "/private/", 9)) {
        memmove(out, out + 8, strlen(out + 8) + 1);
    }
    resolve_links(out, size, keep_last);
}

static void resolve_mac_path(const char *text, int dirfd, char *out, size_t size) {
    resolve_mac_path_or_link(text, dirfd, out, size, 0);
}

static int mac_path_to_windows(const char *mac_abs, wchar_t *wide_text, size_t size) {
    char text[MAX_PATH * 2];
    mac_path_to_host(mac_abs, text, sizeof text);
    size_t length = strlen(text);
    while (length > 3 && (text[length - 1] == '\\')) {
        text[--length] = 0;
    }
    return MultiByteToWideChar(CP_UTF8, 0, text, -1, wide_text, (int)size) > 0;
}

static int g_log_missing = 1;

static void log_missing_file(const char *text) {
    if (g_log_missing) {
        LOG_TRACE("fs: missing %s", text);
    }
}

#define O_ACCMODE 3
#define MAC_O_NONBLOCK 0x4
#define MAC_O_APPEND 0x8
#define MAC_O_CREAT 0x200
#define MAC_O_TRUNC 0x400
#define MAC_O_EXCL 0x800
#define MAC_O_DIRECTORY 0x100000
#define MAC_O_CLOEXEC 0x1000000

static int64_t mac_open(int dirfd, const char *path, int flags, int mode) {
    char mac_file[1024];
    resolve_mac_path(path, dirfd, mac_file, sizeof mac_file);
    (void)mode;
    LOG_TRACE("  open(%s, %#x)", mac_file, flags);
    if (!strcmp(mac_file, "/dev/null")) {
        int fd = fd_allocate(0);
        if (fd < 0) {
            return fd;
        }
        g_open_files[fd] = (MacFile){.type = FD_NULL};
        return fd;
    }
    if (!strcmp(mac_file, "/dev/urandom") || !strcmp(mac_file, "/dev/random")) {
        int fd = fd_allocate(0);
        if (fd < 0) {
            return fd;
        }
        g_open_files[fd] = (MacFile){.type = FD_RANDOM};
        return fd;
    }
    if (!strcmp(mac_file, "/dev/tty")) {
        return -MAC_ENXIO;
    }
    wchar_t text[MAX_PATH * 2];
    mac_path_to_windows(mac_file, text, MAX_PATH * 2);
    DWORD attr = GetFileAttributesW(text);
    int fd;
    if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY)) {
        if ((flags & O_ACCMODE) != 0) {
            return -MAC_EISDIR;
        }
        fd = fd_allocate(0);
        if (fd < 0) {
            return fd;
        }
        HANDLE handle = CreateFileW(text, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0,
                                    OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, 0);
        g_open_files[fd] = (MacFile){.type = FD_DIR,
                                     .handle = handle,
                                     .mac_path = copy_string(mac_file),
                                     .find = INVALID_HANDLE_VALUE,
                                     .cloexec = !!(flags & MAC_O_CLOEXEC)};
        return fd;
    }
    if (flags & MAC_O_DIRECTORY) {
        if (attr == INVALID_FILE_ATTRIBUTES) {
            log_missing_file(mac_file);
            return -MAC_ENOENT;
        }
        return -MAC_ENOTDIR;
    }
    DWORD access = (flags & O_ACCMODE) == 0   ? GENERIC_READ
                   : (flags & O_ACCMODE) == 1 ? GENERIC_WRITE
                                              : GENERIC_READ | GENERIC_WRITE;
    DWORD disp;
    if (flags & MAC_O_CREAT) {
        disp = (flags & MAC_O_EXCL) ? CREATE_NEW : (flags & MAC_O_TRUNC) ? CREATE_ALWAYS : OPEN_ALWAYS;
    } else {
        disp = (flags & MAC_O_TRUNC) ? TRUNCATE_EXISTING : OPEN_EXISTING;
    }
    HANDLE handle = CreateFileW(text, access, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, disp,
                                FILE_ATTRIBUTE_NORMAL, 0);
    if (handle == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
            log_missing_file(mac_file);
        }
        return -mac_errno_from_windows(error);
    }
    report_loading_file(mac_file);
    fd = fd_allocate(0);
    if (fd < 0) {
        CloseHandle(handle);
        return fd;
    }
    g_open_files[fd] = (MacFile){.type = FD_FILE,
                                 .handle = handle,
                                 .flags = flags,
                                 .mac_path = copy_string(mac_file),
                                 .cloexec = !!(flags & MAC_O_CLOEXEC)};
    LOG_TRACE("open %s -> %d", mac_file, fd);
    return fd;
}

static int64_t mac_close(int fd) {
    MacFile *entry = fd_get(fd);
    if (!entry) {
        return -MAC_EBADF;
    }
    if ((entry->type == FD_FILE || entry->type == FD_DIR || entry->type == FD_PIPE) && entry->handle &&
        entry->handle != INVALID_HANDLE_VALUE) {
        CloseHandle(entry->handle);
    }
    if (entry->find && entry->find != INVALID_HANDLE_VALUE) {
        FindClose(entry->find);
    }
    if (entry->type == FD_KQUEUE) {
        kqueue_close(entry->slot);
    }
    if (entry->type == FD_SOCKET) {
        kqueue_fd_closed(fd);
        net_close(entry->handle);
    }
    free(entry->mac_path);
    memset(entry, 0, sizeof *entry);
    return 0;
}

int fd_read_host(int fd, void *buffer, uint64_t length, int64_t offset) {
    MacFile *entry = fd_get(fd);
    if (!entry || entry->type != FD_FILE) {
        return -MAC_EBADF;
    }
    DWORD bytes_read = 0;
    OVERLAPPED overlapped = {0};
    if (offset >= 0) {
        overlapped.Offset = (DWORD)offset;
        overlapped.OffsetHigh = (DWORD)(offset >> 32);
    }
    if (!ReadFile(entry->handle, buffer, (DWORD)length, &bytes_read, offset >= 0 ? &overlapped : NULL)) {
        DWORD error = GetLastError();
        if (error == ERROR_HANDLE_EOF) {
            return 0;
        }
        return -mac_errno_from_windows(error);
    }
    return (int)bytes_read;
}

static int64_t mac_read(int fd, void *buffer, uint64_t length, int64_t offset) {
    MacFile *entry = fd_get(fd);
    if (!entry) {
        return -MAC_EBADF;
    }
    if (length > 0x7FFFFFFF) {
        length = 0x7FFFFFFF;
    }
    vm_touch((uint64_t)buffer, length, 1);
    switch (entry->type) {
        case FD_NULL:
            return 0;
        case FD_RANDOM:
            BCryptGenRandom(NULL, buffer, (ULONG)length, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
            return (int64_t)length;
        case FD_CONSOLE:
        case FD_PIPE: {
            DWORD bytes_read = 0;
            if (entry->type == FD_PIPE && (entry->flags & MAC_O_NONBLOCK)) {
                DWORD available = 0;
                if (PeekNamedPipe(entry->handle, 0, 0, 0, &available, 0) && !available) {
                    return -MAC_EAGAIN;
                }
            }
            if (!ReadFile(entry->handle, buffer, (DWORD)length, &bytes_read, 0)) {
                DWORD error = GetLastError();
                if (error == ERROR_BROKEN_PIPE) {
                    return 0;
                }
                return -mac_errno_from_windows(error);
            }
            return bytes_read;
        }
        case FD_FILE:
            return fd_read_host(fd, buffer, length, offset);
        case FD_DIR:
            return -MAC_EISDIR;
        case FD_SOCKET:
            return net_read(fd, buffer, length);
    }
    return -MAC_EBADF;
}

static int64_t mac_write(int fd, const void *buffer, uint64_t length, int64_t offset) {
    MacFile *entry = fd_get(fd);
    if (!entry) {
        return -MAC_EBADF;
    }
    if (length > 0x7FFFFFFF) {
        length = 0x7FFFFFFF;
    }
    DWORD bytes_written = 0;
    switch (entry->type) {
        case FD_NULL:
            return (int64_t)length;
        case FD_SOCKET:
            return net_write(fd, buffer, length);
        case FD_CONSOLE: {
            char temporary[1024];
            size_t size = length < sizeof temporary - 1 ? length : sizeof temporary - 1;
            memcpy(temporary, buffer, size);
            temporary[size] = 0;
            while (size && (temporary[size - 1] == '\n' || temporary[size - 1] == '\r')) {
                temporary[--size] = 0;
            }
            LOG_INFO("[mac fd%d] %s", entry->slot, temporary);
            return (int64_t)length;
        }
        case FD_PIPE:
            if (!WriteFile(entry->handle, buffer, (DWORD)length, &bytes_written, 0)) {
                return -mac_errno_from_windows(GetLastError());
            }
            return bytes_written;
        case FD_FILE: {
            OVERLAPPED overlapped = {0};
            if (offset >= 0) {
                overlapped.Offset = (DWORD)offset;
                overlapped.OffsetHigh = (DWORD)(offset >> 32);
            } else if (entry->flags & MAC_O_APPEND) {
                overlapped.Offset = 0xFFFFFFFF;
                overlapped.OffsetHigh = 0xFFFFFFFF;
            }
            if (!WriteFile(entry->handle, buffer, (DWORD)length, &bytes_written,
                           (offset >= 0 || (entry->flags & MAC_O_APPEND)) ? &overlapped : NULL)) {
                return -mac_errno_from_windows(GetLastError());
            }
            return bytes_written;
        }
    }
    return -MAC_EBADF;
}

typedef struct {
    int32_t st_dev;
    uint16_t st_mode, st_nlink;
    uint64_t st_ino;
    uint32_t st_uid, st_gid;
    int32_t st_rdev;
    int32_t pad;
    int64_t atime, atime_ns, mtime, mtime_ns, ctime, ctime_ns, btime, btime_ns;
    int64_t st_size, st_blocks;
    int32_t st_blksize;
    uint32_t st_flags, st_gen;
    int32_t st_lspare;
    int64_t st_qspare[2];
} mac_stat64;

_Static_assert(sizeof(mac_stat64) == 144, "stat64 layout");

static void filetime_to_mac(FILETIME file_time, int64_t *seconds_out, int64_t *nanoseconds) {
    uint64_t ticks = ((uint64_t)file_time.dwHighDateTime << 32 | file_time.dwLowDateTime) - 116444736000000000ull;
    *seconds_out = (int64_t)(ticks / 10000000);
    *nanoseconds = (int64_t)(ticks % 10000000) * 100;
}

static void fill_mac_stat(mac_stat64 *info, DWORD attr, FILETIME file_time, FILETIME created, FILETIME accessed,
                          uint64_t size, uint64_t file_number_value) {
    memset(info, 0, sizeof *info);
    info->st_dev = 0x1000010;
    info->st_mode = (attr & FILE_ATTRIBUTE_DIRECTORY) ? (0040000 | 0755)
                                                      : (0100000 | ((attr & FILE_ATTRIBUTE_READONLY) ? 0444 : 0644));
    info->st_nlink = 1;
    info->st_ino = file_number_value ? file_number_value : 2;
    info->st_uid = 501;
    info->st_gid = 20;
    filetime_to_mac(created, &info->atime, &info->atime_ns);
    filetime_to_mac(accessed, &info->mtime, &info->mtime_ns);
    filetime_to_mac(accessed, &info->ctime, &info->ctime_ns);
    filetime_to_mac(file_time, &info->btime, &info->btime_ns);
    info->st_size = (int64_t)size;
    info->st_blocks = (int64_t)((size + 511) / 512);
    info->st_blksize = 4096;
}

static __thread int g_no_follow;

static uint64_t file_number(const char *text) {
    uint64_t h = 1469598103934665603ull;
    for (; *text; text++) {
        h = (h ^ (uint8_t)*text) * 1099511628211ull;
    }
    return h & 0x7FFFFFFFFFFFull;
}

static int64_t mac_stat_path(int dirfd, const char *path, mac_stat64 *info) {
    char mac_file[1024];
    resolve_mac_path_or_link(path, dirfd, mac_file, sizeof mac_file, g_no_follow);
    if (g_no_follow) {
        const char *text = link_target(mac_file);
        if (text) {
            memset(info, 0, sizeof *info);
            info->st_dev = 0x1000010;
            info->st_mode = 0120755;
            info->st_nlink = 1;
            info->st_ino = file_number(mac_file);
            info->st_size = (int64_t)strlen(text);
            info->st_blksize = 4096;
            return 0;
        }
    }
    LOG_TRACE("  stat(%s)", mac_file);
    if (!strncmp(mac_file, "/dev/", 5)) {
        memset(info, 0, sizeof *info);
        info->st_mode = 0020000 | 0666;
        info->st_nlink = 1;
        if (!strcmp(mac_file, "/dev/null") || !strcmp(mac_file, "/dev/urandom") || !strcmp(mac_file, "/dev/random")) {
            return 0;
        }
        return -MAC_ENOENT;
    }
    wchar_t name_text[MAX_PATH * 2];
    mac_path_to_windows(mac_file, name_text, MAX_PATH * 2);
    WIN32_FILE_ATTRIBUTE_DATA file_data;
    if (!GetFileAttributesExW(name_text, GetFileExInfoStandard, &file_data)) {
        DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
            log_missing_file(mac_file);
            return -MAC_ENOENT;
        }
        return -mac_errno_from_windows(error);
    }
    uint64_t h = file_number(mac_file);
    fill_mac_stat(info, file_data.dwFileAttributes, file_data.ftCreationTime, file_data.ftLastAccessTime,
                  file_data.ftLastWriteTime, ((uint64_t)file_data.nFileSizeHigh << 32) | file_data.nFileSizeLow, h);
    return 0;
}

static int64_t mac_stat_fd(int fd, mac_stat64 *info) {
    MacFile *entry = fd_get(fd);
    if (!entry) {
        return -MAC_EBADF;
    }
    if (entry->type == FD_CONSOLE || entry->type == FD_NULL || entry->type == FD_RANDOM) {
        memset(info, 0, sizeof *info);
        info->st_mode = 0020000 | 0620;
        info->st_nlink = 1;
        info->st_rdev = 0x10000 | fd;
        info->st_blksize = 65536;
        return 0;
    }
    if (entry->type == FD_PIPE || entry->type == FD_KQUEUE) {
        memset(info, 0, sizeof *info);
        info->st_mode = 0010000 | 0600;
        info->st_blksize = 65536;
        return 0;
    }
    if (entry->mac_path) {
        return mac_stat_path(-1, entry->mac_path, info);
    }
    return -MAC_EBADF;
}

static int next_folder_entry(MacFile *entry) {
    if (entry->has_entry) {
        return 1;
    }
    entry->is_link = 0;
    if (entry->find_done) {
        const char *text = entry->mac_path ? next_link_in_folder(entry->mac_path, &entry->link_position) : NULL;
        if (!text) {
            return 0;
        }
        memset(&entry->find_data, 0, sizeof entry->find_data);
        MultiByteToWideChar(CP_UTF8, 0, text, -1, entry->find_data.cFileName, MAX_PATH);
        entry->is_link = 1;
        return entry->has_entry = 1;
    }
    if (!entry->find || entry->find == INVALID_HANDLE_VALUE) {
        wchar_t name_text[MAX_PATH * 2];
        mac_path_to_windows(entry->mac_path, name_text, MAX_PATH * 2 - 3);
        wcscat(name_text, L"\\*");
        entry->find = FindFirstFileW(name_text, &entry->find_data);
        if (entry->find == INVALID_HANDLE_VALUE) {
            entry->find_done = 1;
            return next_folder_entry(entry);
        }
    } else if (!FindNextFileW(entry->find, &entry->find_data)) {
        entry->find_done = 1;
        return next_folder_entry(entry);
    }
    return entry->has_entry = 1;
}

static int64_t mac_getdirentries64(int fd, uint8_t *buffer, uint64_t nbytes, uint64_t *basep) {
    MacFile *entry = fd_get(fd);
    if (!entry || entry->type != FD_DIR) {
        return -MAC_EBADF;
    }
    uint64_t used = 0;
    while (next_folder_entry(entry)) {
        char name[1024];
        int count = WideCharToMultiByte(CP_UTF8, 0, entry->find_data.cFileName, -1, name, sizeof name, 0, 0) - 1;
        uint16_t reclen = (uint16_t)((21 + count + 1 + 3) & ~3);
        if (used + reclen > nbytes) {
            if (!used) {
                return -MAC_EINVAL;
            }
            break;
        }
        uint8_t *bytes = buffer + used;
        char entry_path[1024];
        resolve_mac_path(name, fd, entry_path, sizeof entry_path);
        uint64_t file_number_value = file_number(entry_path), seek = entry->folder_position + 1;
        uint16_t nl16 = (uint16_t)count;
        memcpy(bytes, &file_number_value, 8);
        memcpy(bytes + 8, &seek, 8);
        memcpy(bytes + 16, &reclen, 2);
        memcpy(bytes + 18, &nl16, 2);
        bytes[20] = entry->is_link ? 10 : (entry->find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 4 : 8;
        memcpy(bytes + 21, name, count + 1);
        memset(bytes + 21 + count + 1, 0, reclen - 21 - count - 1);
        used += reclen;
        entry->folder_position++;
        entry->has_entry = 0;
    }
    if (basep) {
        *basep = entry->folder_position;
    }
    return (int64_t)used;
}

#include "attribute_list.inc"

const uint8_t *machine_uuid(void) {
    static uint8_t bytes[16];
    static int have;
    if (!have) {
        char text[80] = "", machine_text[128];
        DWORD length = sizeof text;
        RegGetValueA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Cryptography", "MachineGuid",
                     RRF_RT_REG_SZ | RRF_SUBKEY_WOW6464KEY, NULL, text, &length);
        int text_length = snprintf(machine_text, sizeof machine_text, "macload-host-uuid:%s", text);
        uint8_t data_bytes[32];
        BCryptHash(BCRYPT_SHA256_ALG_HANDLE, NULL, 0, (PUCHAR)machine_text, (ULONG)text_length, data_bytes, 32);
        memcpy(bytes, data_bytes, 16);
        bytes[6] = (bytes[6] & 0x0F) | 0x50;
        bytes[8] = (bytes[8] & 0x3F) | 0x80;
        have = 1;
    }
    return bytes;
}

static char g_cpu_name[64], g_hostname[64] = "macload";

static int cpu_count(void) {
    SYSTEM_INFO system_info;
    GetSystemInfo(&system_info);
    return (int)system_info.dwNumberOfProcessors;
}

static uint64_t memory_size(void) {
    MEMORYSTATUSEX memory_status = {sizeof memory_status};
    GlobalMemoryStatusEx(&memory_status);
    return memory_status.ullTotalPhys;
}

static int return_int(void *result_buffer, uint64_t *oldlenp, uint64_t value) {
    if (!oldlenp) {
        return 0;
    }
    if (!result_buffer) {
        *oldlenp = 8;
        return 0;
    }
    if (*oldlenp >= 8) {
        memcpy(result_buffer, &value, 8);
        *oldlenp = 8;
    } else if (*oldlenp >= 4) {
        uint32_t x = (uint32_t)value;
        memcpy(result_buffer, &x, 4);
        *oldlenp = 4;
    } else {
        return -MAC_ENOMEM;
    }
    return 0;
}

static int return_i32(void *result_buffer, uint64_t *oldlenp, uint32_t value) {
    if (!oldlenp) {
        return 0;
    }
    if (!result_buffer) {
        *oldlenp = 4;
        return 0;
    }
    if (*oldlenp >= 8) {
        uint64_t x = value;
        memcpy(result_buffer, &x, 8);
        *oldlenp = 8;
        return 0;
    }
    if (*oldlenp < 4) {
        return -MAC_ENOMEM;
    }
    memcpy(result_buffer, &value, 4);
    *oldlenp = 4;
    return 0;
}

static int return_string(void *result_buffer, uint64_t *oldlenp, const char *text) {
    size_t size = strlen(text) + 1;
    if (!oldlenp) {
        return 0;
    }
    if (!result_buffer) {
        *oldlenp = size;
        return 0;
    }
    if (*oldlenp < size) {
        *oldlenp = size;
        return -MAC_ENOMEM;
    }
    memcpy(result_buffer, text, size);
    *oldlenp = size;
    return 0;
}

static int return_bytes(void *result_buffer, uint64_t *oldlenp, const void *data, size_t size) {
    if (!oldlenp) {
        return 0;
    }
    if (!result_buffer) {
        *oldlenp = size;
        return 0;
    }
    if (*oldlenp < size) {
        *oldlenp = size;
        return -MAC_ENOMEM;
    }
    memcpy(result_buffer, data, size);
    *oldlenp = size;
    return 0;
}

static int has_cpu_feature(int leaf, int subleaf, int register_index, int bit_index) {
    int cpuid_words[4];
    __cpuidex(cpuid_words, leaf, subleaf);
    return (cpuid_words[register_index] >> bit_index) & 1;
}

static int sysctl_by_name(const char *name, void *result_buffer, uint64_t *oldlenp) {
    int count = cpu_count();
    if (!g_cpu_name[0]) {
        int cpuid_words[12];
        __cpuid(cpuid_words, 0x80000002);
        __cpuid(cpuid_words + 4, 0x80000003);
        __cpuid(cpuid_words + 8, 0x80000004);
        memcpy(g_cpu_name, cpuid_words, 48);
        g_cpu_name[48] = 0;
        char *text = g_cpu_name;
        while (*text == ' ') {
            text++;
        }
        memmove(g_cpu_name, text, strlen(text) + 1);
    }

    struct {
        const char *n;
        uint64_t v;
    } ints[] = {
        {"hw.ncpu", count},
        {"hw.activecpu", count},
        {"hw.logicalcpu", count},
        {"hw.logicalcpu_max", count},
        {"hw.physicalcpu", count / 2},
        {"hw.physicalcpu_max", count / 2},
        {"hw.availcpu", count},
        {"hw.packages", 1},
        {"hw.memsize", memory_size()},
        {"hw.physmem", memory_size()},
        {"hw.usermem", memory_size()},
        {"hw.pagesize", 4096},
        {"hw.pagesize32", 4096},
        {"hw.cachelinesize", 64},
        {"hw.l1icachesize", 32768},
        {"hw.l1dcachesize", 49152},
        {"hw.l2cachesize", 1048576},
        {"hw.l3cachesize", 100663296},
        {"hw.cpufrequency", 4700000000ull},
        {"hw.cpufrequency_max", 5200000000ull},
        {"hw.cpufrequency_min", 600000000},
        {"hw.busfrequency", 100000000},
        {"hw.tbfrequency", 1000000000},
        {"hw.byteorder", 1234},
        {"hw.cputype", 7},
        {"hw.cpusubtype", 8},
        {"hw.cpu64bit_capable", 1},
        {"hw.cpufamily", 0x37fc219f},
        {"hw.vectorunit", 1},
        {"hw.nperflevels", 1},
        {"hw.perflevel0.logicalcpu", count},
        {"hw.perflevel0.physicalcpu", count / 2},
        {"hw.optional.x86_64", 1},
        {"hw.optional.floatingpoint", 1},
        {"hw.optional.mmx", 1},
        {"hw.optional.sse", 1},
        {"hw.optional.sse2", 1},
        {"hw.optional.sse3", 1},
        {"hw.optional.supplementalsse3", 1},
        {"hw.optional.sse4_1", 1},
        {"hw.optional.sse4_2", 1},
        {"hw.optional.aes", 1},
        {"hw.optional.avx1_0", 1},
        {"hw.optional.rdrand", 1},
        {"hw.optional.f16c", 1},
        {"hw.optional.enfstrg", 1},
        {"hw.optional.fma", 1},
        {"hw.optional.avx2_0", 1},
        {"hw.optional.bmi1", 1},
        {"hw.optional.bmi2", 1},
        {"hw.optional.rtm", 0},
        {"hw.optional.hle", 0},
        {"hw.optional.adx", has_cpu_feature(7, 0, 1, 19)},
        {"hw.optional.mpx", 0},
        {"hw.optional.sgx", 0},
        {"hw.optional.avx512f", 0},
        {"hw.optional.avx512cd", 0},
        {"hw.optional.avx512dq", 0},
        {"hw.optional.avx512bw", 0},
        {"hw.optional.avx512vl", 0},
        {"hw.optional.avx512ifma", 0},
        {"hw.optional.avx512vbmi", 0},
        {"kern.argmax", 1048576},
        {"kern.maxfiles", 245760},
        {"kern.maxfilesperproc", 10240},
        {"kern.maxproc", 4000},
        {"kern.maxprocperuid", 2666},
        {"kern.hv_vmm_present", 0},
        {"kern.secure_kernel", 0},
        {"kern.safeboot", 0},
        {"kern.memorystatus_level", 90},
        {"kern.willshutdown", 0},
        {"kern.ipc.somaxconn", 128},
        {"kern.posix1version", 200112},
        {"kern.ngroups", 16},
        {"kern.saveids", 1},
        {"kern.osvariant_status", 0},
        {"kern.development", 0},
        {"kern.hv_support", 0},
        {"kern.num_tasks", 4096},
        {"kern.num_taskthreads", 4096},
        {"kern.num_threads", 40960},
        {"kern.osreldate", 250700},
        {"kern.stack_size", 524288},
        {"kern.stack_depth_max", 0},
        {"machdep.cpu.family", 6},
        {"machdep.cpu.model", 158},
        {"machdep.cpu.stepping", 0},
        {"machdep.cpu.core_count", (uint64_t)count / 2},
        {"machdep.cpu.thread_count", (uint64_t)count},
        {"machdep.cpu.cores_per_package", (uint64_t)count / 2},
        {"machdep.cpu.logical_per_package", (uint64_t)count},
        {"vm.memory_pressure", 0},
        {"vm.page_free_count", 1000000},
        {"vm.pagesize", 4096},
        {"debug.lowpri_throttle_enabled", 0},
        {"security.mac.sandbox.sentinel", 0},
    };

    for (size_t i = 0; i < sizeof ints / sizeof *ints; i++) {
        if (!strcmp(name, ints[i].n)) {
            if (!strncmp(name, "hw.optional.", 12) || !strncmp(name, "kern.hv", 7) || !strcmp(name, "hw.ncpu") ||
                !strcmp(name, "hw.activecpu") || !strncmp(name, "hw.logical", 10) ||
                !strncmp(name, "hw.physicalcpu", 14) || !strcmp(name, "hw.availcpu") ||
                !strncmp(name, "machdep.cpu", 11) || !strcmp(name, "kern.argmax") || !strncmp(name, "kern.max", 8)) {
                return return_i32(result_buffer, oldlenp, (uint32_t)ints[i].v);
            }
            return return_int(result_buffer, oldlenp, ints[i].v);
        }
    }

    struct {
        const char *n;
        const char *v;
    } strs[] = {
        {"kern.ostype", "Darwin"},
        {"kern.osrelease", "25.7.0"},
        {"kern.osversion", "25G429"},
        {"kern.osproductversion", "26.7.4"},
        {"kern.osproductversioncompat", "16.0"},
        {"kern.iossupportversion", "26.7"},
        {"kern.version",
         "Darwin Kernel Version 25.7.0: Thu Nov 20 21:30:00 PST 2026; root:xnu-12377.140.9~1/RELEASE_X86_64"},
        {"kern.hostname", g_hostname},
        {"kern.nisdomainname", ""},
        {"kern.bootargs", ""},
        {"kern.uuid", "5D7C1E2A-0B1C-4D2E-9F3A-6B7C8D9E0F10"},
        {"kern.bootsessionuuid", "8A3F1B2C-4D5E-6F70-8192-A3B4C5D6E7F8"},
        {"kern.osbuildconfig", "release"},
        {"kern.osvariant", ""},
        {"hw.machine", "x86_64"},
        {"hw.model", "Macmini8,1"},
        {"hw.product", "Macmini8,1"},
        {"hw.target", "J174"},
        {"hw.targettype", "Mac"},
        {"machdep.cpu.brand_string", g_cpu_name},
        {"machdep.cpu.vendor", "GenuineIntel"},
        {"machdep.cpu.features",
         "FPU VME DE PSE TSC MSR PAE MCE CX8 APIC SEP MTRR PGE MCA CMOV PAT PSE36 CLFSH MMX FXSR SSE SSE2 HTT SSE3 "
         "PCLMULQDQ SSSE3 FMA CX16 SSE4.1 SSE4.2 MOVBE POPCNT AES XSAVE OSXSAVE AVX1.0 RDRAND F16C"},
        {"machdep.cpu.leaf7_features",
         "RDWRFSGS BMI1 AVX2 SMEP BMI2 ERMS INVPCID FPU_CSDS MPX RDSEED ADX SMAP CLFSOPT IPT SHA"},
        {"machdep.cpu.extfeatures", "SYSCALL XD 1GBPAGE EM64T LAHF LZCNT PREFETCHW RDTSCP TSCI"},
        {"user.cs_path", "/usr/bin:/bin:/usr/sbin:/sbin"},
    };

    for (size_t i = 0; i < sizeof strs / sizeof *strs; i++) {
        if (!strcmp(name, strs[i].n)) {
            return return_string(result_buffer, oldlenp, strs[i].v);
        }
    }
    if (!strcmp(name, "kern.boottime")) {
        FILETIME file_time;
        GetSystemTimeAsFileTime(&file_time);
        int64_t boot_seconds, nanoseconds;
        filetime_to_mac(file_time, &boot_seconds, &nanoseconds);
        int64_t timeout[2] = {boot_seconds - (int64_t)(GetTickCount64() / 1000), 0};
        return return_bytes(result_buffer, oldlenp, timeout, 16);
    }
    if (!strcmp(name, "vm.loadavg")) {
        struct {
            uint32_t l[3];
            uint32_t pad;
            int64_t fscale;
        } local_app_data = {{2048, 2048, 2048}, 0, 2048};

        return return_bytes(result_buffer, oldlenp, &local_app_data, 24);
    }
    if (!strcmp(name, "vm.swapusage")) {
        uint8_t bytes[32] = {0};
        return return_bytes(result_buffer, oldlenp, bytes, 32);
    }
    if (!strcmp(name, "kern.usrstack64")) {
        return return_int(result_buffer, oldlenp, 0x7FF7BFF00000ull);
    }
    LOG_TRACE("sysctl %s: ENOENT", name);
    return -MAC_ENOENT;
}

static const char *sysctl_name_from_mib(const int *oid, unsigned count) {
    if (count < 2) {
        return NULL;
    }
    if (oid[0] == 1) {
        switch (oid[1]) {
            case 1:
                return "kern.ostype";
            case 2:
                return "kern.osrelease";
            case 4:
                return "kern.version";
            case 6:
                return "kern.maxproc";
            case 7:
                return "kern.maxfiles";
            case 8:
                return "kern.argmax";
            case 10:
                return "kern.hostname";
            case 21:
                return "kern.boottime";
            case 22:
                return "kern.nisdomainname";
            case 29:
                return "kern.maxfilesperproc";
            case 65:
                return "kern.osversion";
            case 66:
                return "kern.safeboot";
            case 59:
                return "kern.usrstack64";
        }
    }
    if (oid[0] == 6) {
        switch (oid[1]) {
            case 1:
                return "hw.machine";
            case 2:
                return "hw.model";
            case 3:
                return "hw.ncpu";
            case 4:
                return "hw.byteorder";
            case 5:
                return "hw.physmem";
            case 6:
                return "hw.usermem";
            case 7:
                return "hw.pagesize";
            case 15:
                return "hw.cpufrequency";
            case 14:
                return "hw.busfrequency";
            case 16:
                return "hw.cachelinesize";
            case 17:
                return "hw.l1icachesize";
            case 18:
                return "hw.l1dcachesize";
            case 20:
                return "hw.l2cachesize";
            case 22:
                return "hw.l3cachesize";
            case 23:
                return "hw.tbfrequency";
            case 24:
                return "hw.memsize";
            case 25:
                return "hw.availcpu";
        }
    }
    if (oid[0] == 2 && oid[1] == 2) {
        return "vm.loadavg";
    }
    if (oid[0] == 2 && oid[1] == 5) {
        return "vm.swapusage";
    }
    if (oid[0] == 8 && oid[1] == 1) {
        return "user.cs_path";
    }
    return NULL;
}

static char *g_oid_names[1024];
static int g_oid_count;

static int64_t mac_sysctl(int *oid_value, unsigned namelen, void *result_buffer, uint64_t *oldlenp, void *newp,
                          uint64_t newlen) {
    if (namelen >= 2 && oid_value[0] == 0 && oid_value[1] == 3) {
        char text[256];
        size_t size = newlen < 255 ? newlen : 255;
        memcpy(text, newp, size);
        text[size] = 0;
        uint64_t probe = 0;
        if (sysctl_by_name(text, NULL, &probe) < 0) {
            return -MAC_ENOENT;
        }
        int index = -1;
        for (int i = 0; i < g_oid_count; i++) {
            if (!strcmp(g_oid_names[i], text)) {
                index = i;
            }
        }
        if (index < 0 && g_oid_count < 1024) {
            index = g_oid_count;
            g_oid_names[g_oid_count++] = copy_string(text);
        }
        int new_oid[2] = {9999, index};
        return return_bytes(result_buffer, oldlenp, new_oid, 8);
    }
    if (namelen >= 2 && oid_value[0] == 9999 && oid_value[1] >= 0 && oid_value[1] < g_oid_count) {
        return sysctl_by_name(g_oid_names[oid_value[1]], result_buffer, oldlenp);
    }
    if (namelen >= 3 && oid_value[0] == 1 && oid_value[1] == 14) {
        uint8_t process_info[648] = {0};
        if (namelen >= 4 && oid_value[2] == 1 && oid_value[3] != g_process_id) {
            return return_bytes(result_buffer, oldlenp, process_info, 0);
        }
        int32_t pid = g_process_id;
        memcpy(process_info + 40, &pid, 4);
        process_info[36] = 2;
        memcpy(process_info + 243, "RobloxPlayer", 13);
        return return_bytes(result_buffer, oldlenp, process_info, sizeof process_info);
    }
    if (namelen >= 3 && oid_value[0] == 1 && oid_value[1] == 49) {
        static uint8_t bytes[65536];
        size_t used = 0;
        int32_t argc = g_mac_argc;
        memcpy(bytes, &argc, 4);
        used = 4;
        used += sprintf((char *)bytes + used, "%s", g_mac_exe_path) + 1;
        while (used & 7) {
            bytes[used++] = 0;
        }
        for (int i = 0; i < g_mac_argc; i++) {
            used += sprintf((char *)bytes + used, "%s", g_mac_argv[i]) + 1;
        }
        for (int i = 0; g_mac_envp && g_mac_envp[i] && used < sizeof bytes - 4096; i++) {
            used += sprintf((char *)bytes + used, "%s", g_mac_envp[i]) + 1;
        }
        return return_bytes(result_buffer, oldlenp, bytes, used);
    }
    if (namelen >= 2 && oid_value[0] == 1 && oid_value[1] == 38) {
        return return_i32(result_buffer, oldlenp, 0);
    }
    const char *name = sysctl_name_from_mib(oid_value, namelen);
    if (name) {
        return sysctl_by_name(name, result_buffer, oldlenp);
    }
    LOG_TRACE("sysctl mib {%d,%d,%d}: ENOENT", oid_value[0], namelen > 1 ? oid_value[1] : -1,
              namelen > 2 ? oid_value[2] : -1);
    return -MAC_ENOENT;
}

static uint8_t g_signal_actions[32][24];

static int64_t mac_statfs(void *buffer) {
    uint8_t *bytes = buffer;
    memset(bytes, 0, 2168);
    uint32_t bsize = 4096;
    memcpy(bytes, &bsize, 4);
    int32_t block_size = 1048576;
    memcpy(bytes + 4, &block_size, 4);
    uint64_t blocks = 250000000, freeb = 100000000;
    memcpy(bytes + 8, &blocks, 8);
    memcpy(bytes + 16, &freeb, 8);
    memcpy(bytes + 24, &freeb, 8);
    uint64_t files = 1000000000;
    memcpy(bytes + 32, &files, 8);
    memcpy(bytes + 40, &files, 8);
    uint32_t type = 0x1a;
    memcpy(bytes + 60, &type, 4);
    uint32_t flags = 0x0000d080;
    memcpy(bytes + 64, &flags, 4);
    memcpy(bytes + 72, "apfs", 5);
    memcpy(bytes + 88, "/", 2);
    memcpy(bytes + 88 + 1024, "/dev/disk1s1", 13);
    return 0;
}

static void sleep_nanoseconds(uint64_t nanoseconds) {
    if (nanoseconds >= 100000) {
        sleep_until(mach_time_now() + nanoseconds);
        return;
    }
    LARGE_INTEGER frequency, before, after;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&before);
    uint64_t ticks = nanoseconds * (uint64_t)frequency.QuadPart / 1000000000ull;
    do {
        SwitchToThread();
        QueryPerformanceCounter(&after);
    } while ((uint64_t)(after.QuadPart - before.QuadPart) < ticks);
}

static uint8_t g_warned[1024];

int64_t handle_bsd_syscall(int number, SyscallArgs *args) {
    uint64_t *address_inout = args->a;
    static int std_init;
    if (!std_init) {
        std_init = 1;
        open_standard_fds();
    }
    LOG_TRACE("bsd %d (%#llx, %#llx, %#llx, %#llx)", number, (unsigned long long)address_inout[0],
              (unsigned long long)address_inout[1], (unsigned long long)address_inout[2],
              (unsigned long long)address_inout[3]);
    if (net_handles(number)) {
        return net_syscall(number, args);
    }
    switch (number) {
        case 1:
            LOG_INFO("macOS process called exit(%d)", (int)address_inout[0]);
            fflush(0);
            ExitProcess((UINT)address_inout[0]);
        case 3:
        case 396:
            return mac_read((int)address_inout[0], (void *)address_inout[1], address_inout[2], -1);
        case 4:
        case 397:
            return mac_write((int)address_inout[0], (void *)address_inout[1], address_inout[2], -1);
        case 5:
        case 398:
            return mac_open(-2, (const char *)address_inout[0], (int)address_inout[1], (int)address_inout[2]);
        case 463:
        case 464:
            return mac_open((int)address_inout[0], (const char *)address_inout[1], (int)address_inout[2],
                            (int)address_inout[3]);
        case 216:
            return mac_open(-2, (const char *)address_inout[0], (int)address_inout[1], (int)address_inout[4]);
        case 441:
            return mac_open(-2, (const char *)address_inout[0], (int)address_inout[3], (int)address_inout[4]);
        case 6:
        case 399:
        case 442:
            return mac_close((int)address_inout[0]);
        case 153:
        case 414:
            return mac_read((int)address_inout[0], (void *)address_inout[1], address_inout[2],
                            (int64_t)address_inout[3]);
        case 154:
        case 415:
            return mac_write((int)address_inout[0], (void *)address_inout[1], address_inout[2],
                             (int64_t)address_inout[3]);
        case 120:
        case 411:
        case 121:
        case 412: {
            struct MacIoVec {
                void *b;
                uint64_t l;
            } *vectors = (void *)address_inout[1];

            int64_t total = 0;
            for (int i = 0; i < (int)address_inout[2]; i++) {
                int64_t value = (number == 120 || number == 411)
                                    ? mac_read((int)address_inout[0], vectors[i].b, vectors[i].l, -1)
                                    : mac_write((int)address_inout[0], vectors[i].b, vectors[i].l, -1);
                if (value < 0) {
                    return total ? total : value;
                }
                total += value;
                if ((uint64_t)value < vectors[i].l) {
                    break;
                }
            }
            return total;
        }
        case 199: {
            MacFile *entry = fd_get((int)address_inout[0]);
            if (!entry) {
                return -MAC_EBADF;
            }
            if (entry->type == FD_DIR) {
                if (address_inout[1] == 0 && address_inout[2] == 0) {
                    if (entry->find && entry->find != INVALID_HANDLE_VALUE) {
                        FindClose(entry->find);
                    }
                    entry->find = INVALID_HANDLE_VALUE;
                    entry->find_done = entry->has_entry = entry->link_position = 0;
                    entry->folder_position = 0;
                }
                return 0;
            }
            if (entry->type != FD_FILE) {
                return -MAC_ESPIPE;
            }
            LARGE_INTEGER distance, new_position;
            distance.QuadPart = (int64_t)address_inout[1];
            if (!SetFilePointerEx(entry->handle, distance, &new_position, (DWORD)address_inout[2])) {
                return -MAC_EINVAL;
            }
            return new_position.QuadPart;
        }
        case 201: {
            MacFile *entry = fd_get((int)address_inout[0]);
            if (!entry || entry->type != FD_FILE) {
                return -MAC_EBADF;
            }
            FILE_END_OF_FILE_INFO end_of_file;
            end_of_file.EndOfFile.QuadPart = (int64_t)address_inout[1];
            return SetFileInformationByHandle(entry->handle, FileEndOfFileInfo, &end_of_file, sizeof end_of_file)
                       ? 0
                       : -mac_errno_from_windows(GetLastError());
        }
        case 95:
        case 408:
        case 190:
            return 0;
        case 338:
            return mac_stat_path(-2, (const char *)address_inout[0], (mac_stat64 *)address_inout[1]);
        case 340: {
            g_no_follow = 1;
            int64_t value = mac_stat_path(-2, (const char *)address_inout[0], (mac_stat64 *)address_inout[1]);
            g_no_follow = 0;
            return value;
        }
        case 339:
            return mac_stat_fd((int)address_inout[0], (mac_stat64 *)address_inout[1]);
        case 470:
        case 469: {
            g_no_follow = (address_inout[3] & 0x20) != 0;
            int64_t value =
                mac_stat_path((int)address_inout[0], (const char *)address_inout[1], (mac_stat64 *)address_inout[2]);
            g_no_follow = 0;
            return value;
        }
        case 344:
            return mac_getdirentries64((int)address_inout[0], (uint8_t *)address_inout[1], address_inout[2],
                                       (uint64_t *)address_inout[3]);
        case 33:
        case 466: {
            mac_stat64 info;
            const char *text = number == 33 ? (const char *)address_inout[0] : (const char *)address_inout[1];
            int64_t value = mac_stat_path(number == 33 ? -2 : (int)address_inout[0], text, &info);
            return value < 0 ? value : 0;
        }
        case 136:
        case 475: {
            char mac_file[1024];
            resolve_mac_path(number == 136 ? (const char *)address_inout[0] : (const char *)address_inout[1],
                             number == 136 ? -2 : (int)address_inout[0], mac_file, sizeof mac_file);
            wchar_t name_text[MAX_PATH * 2];
            mac_path_to_windows(mac_file, name_text, MAX_PATH * 2);
            return CreateDirectoryW(name_text, 0) ? 0 : -mac_errno_from_windows(GetLastError());
        }
        case 137: {
            char mac_file[1024];
            resolve_mac_path((const char *)address_inout[0], -2, mac_file, sizeof mac_file);
            wchar_t name_text[MAX_PATH * 2];
            mac_path_to_windows(mac_file, name_text, MAX_PATH * 2);
            return RemoveDirectoryW(name_text) ? 0 : -mac_errno_from_windows(GetLastError());
        }
        case 10:
        case 472: {
            char mac_file[1024];
            resolve_mac_path(number == 10 ? (const char *)address_inout[0] : (const char *)address_inout[1],
                             number == 10 ? -2 : (int)address_inout[0], mac_file, sizeof mac_file);
            wchar_t name_text[MAX_PATH * 2];
            mac_path_to_windows(mac_file, name_text, MAX_PATH * 2);
            if (number == 472 && (address_inout[2] & 0x80)) {
                return RemoveDirectoryW(name_text) ? 0 : -mac_errno_from_windows(GetLastError());
            }
            return DeleteFileW(name_text) ? 0 : -mac_errno_from_windows(GetLastError());
        }
        case 128:
        case 465:
        case 488: {
            const char *from = number == 128 ? (const char *)address_inout[0] : (const char *)address_inout[1];
            const char *destination = number == 128 ? (const char *)address_inout[1] : (const char *)address_inout[3];
            char mac_from[1024], mac_to[1024];
            resolve_mac_path(from, number == 128 ? -2 : (int)address_inout[0], mac_from, sizeof mac_from);
            resolve_mac_path(destination, number == 128 ? -2 : (int)address_inout[2], mac_to, sizeof mac_to);
            wchar_t wide_from[MAX_PATH * 2], wide_to[MAX_PATH * 2];
            mac_path_to_windows(mac_from, wide_from, MAX_PATH * 2);
            mac_path_to_windows(mac_to, wide_to, MAX_PATH * 2);
            return MoveFileExW(wide_from, wide_to, MOVEFILE_REPLACE_EXISTING) ? 0
                                                                              : -mac_errno_from_windows(GetLastError());
        }
        case 58:
        case 473: {
            char mac_file[1024];
            resolve_mac_path_or_link((const char *)address_inout[number == 473],
                                     number == 473 ? (int)address_inout[0] : -2, mac_file, sizeof mac_file, 1);
            const char *part = link_target(mac_file);
            if (!part) {
                return -MAC_EINVAL;
            }
            uint64_t capacity = address_inout[number == 473 ? 3 : 2], length = strlen(part);
            if (length > capacity) {
                length = capacity;
            }
            memcpy((void *)address_inout[number == 473 ? 2 : 1], part, length);
            return (int64_t)length;
        }
        case 12: {
            char mac_file[1024];
            resolve_mac_path((const char *)address_inout[0], -2, mac_file, sizeof mac_file);
            snprintf(g_current_folder, sizeof g_current_folder, "%s", mac_file);
            return 0;
        }
        case 13:
        case 349: {
            MacFile *entry = fd_get((int)address_inout[0]);
            if (!entry || !entry->mac_path) {
                return -MAC_EBADF;
            }
            snprintf(g_current_folder, sizeof g_current_folder, "%s", entry->mac_path);
            return 0;
        }
        case 348: {
            char mac_file[1024];
            resolve_mac_path((const char *)address_inout[0], -2, mac_file, sizeof mac_file);
            snprintf(g_current_folder, sizeof g_current_folder, "%s", mac_file);
            return 0;
        }
        case 60: {
            int old_flags = g_umask;
            g_umask = (int)address_inout[0];
            return old_flags;
        }
        case 15:
        case 16:
        case 123:
        case 124:
        case 364:
        case 467:
        case 468:
        case 34:
        case 35:
            return 0;
        case 138:
        case 139:
            return 0;
        case 41: {
            MacFile *entry = fd_get((int)address_inout[0]);
            if (!entry) {
                return -MAC_EBADF;
            }
            int new_fd = fd_allocate(0);
            if (new_fd < 0) {
                return new_fd;
            }
            g_open_files[new_fd] = *entry;
            g_open_files[new_fd].mac_path = entry->mac_path ? copy_string(entry->mac_path) : NULL;
            g_open_files[new_fd].find = INVALID_HANDLE_VALUE;
            if (entry->handle && entry->handle != INVALID_HANDLE_VALUE && entry->type != FD_CONSOLE) {
                DuplicateHandle(GetCurrentProcess(), entry->handle, GetCurrentProcess(), &g_open_files[new_fd].handle,
                                0, 0, DUPLICATE_SAME_ACCESS);
            }
            return new_fd;
        }
        case 90: {
            int old_fd = (int)address_inout[0], lowest_fd = (int)address_inout[1];
            MacFile *entry = fd_get(old_fd);
            if (!entry || lowest_fd < 0 || lowest_fd >= MAX_FILES) {
                return -MAC_EBADF;
            }
            if (old_fd == lowest_fd) {
                return lowest_fd;
            }
            if (g_open_files[lowest_fd].type > 0) {
                mac_close(lowest_fd);
            }
            g_open_files[lowest_fd] = *entry;
            g_open_files[lowest_fd].mac_path = entry->mac_path ? copy_string(entry->mac_path) : NULL;
            g_open_files[lowest_fd].find = INVALID_HANDLE_VALUE;
            if (entry->handle && entry->handle != INVALID_HANDLE_VALUE && entry->type != FD_CONSOLE) {
                DuplicateHandle(GetCurrentProcess(), entry->handle, GetCurrentProcess(),
                                &g_open_files[lowest_fd].handle, 0, 0, DUPLICATE_SAME_ACCESS);
            }
            return lowest_fd;
        }
        case 92:
        case 406: {
            MacFile *entry = fd_get((int)address_inout[0]);
            if (!entry) {
                return -MAC_EBADF;
            }
            switch ((int)address_inout[1]) {
                case 0:
                case 67: {
                    int new_fd = fd_allocate((int)address_inout[2]);
                    if (new_fd < 0) {
                        return new_fd;
                    }
                    g_open_files[new_fd] = *entry;
                    g_open_files[new_fd].mac_path = entry->mac_path ? copy_string(entry->mac_path) : NULL;
                    if (entry->handle && entry->handle != INVALID_HANDLE_VALUE && entry->type != FD_CONSOLE) {
                        DuplicateHandle(GetCurrentProcess(), entry->handle, GetCurrentProcess(),
                                        &g_open_files[new_fd].handle, 0, 0, DUPLICATE_SAME_ACCESS);
                    }
                    return new_fd;
                }
                case 1:
                    return entry->cloexec;
                case 2:
                    entry->cloexec = (int)(address_inout[2] & 1);
                    return 0;
                case 3:
                    return entry->flags & ~MAC_O_CLOEXEC;
                case 4:
                    if (entry->type == FD_SOCKET) {
                        net_set_nonblock((int)address_inout[0], ((int)address_inout[2] & MAC_O_NONBLOCK) != 0);
                    }
                    entry->flags = (entry->flags & O_ACCMODE) | ((int)address_inout[2] & ~O_ACCMODE);
                    return 0;
                case 50:
                    if (!entry->mac_path) {
                        return -MAC_EBADF;
                    }
                    snprintf((char *)address_inout[2], 1024, "%s", entry->mac_path);
                    return 0;
                case 61:
                case 83:
                case 97: {
                    uint64_t *signature_info = (uint64_t *)address_inout[2];
                    int64_t end = check_code_signature((int)address_inout[0], (int64_t)signature_info[0],
                                                       signature_info[1], signature_info[2], entry->mac_path);
                    if (end < 0) {
                        return end;
                    }
                    if ((int)address_inout[1] != 61) {
                        signature_info[0] = (uint64_t)end;
                    }
                    return 0;
                }
                case 98:
                    return 0;
                case 7: {
                    struct {
                        int64_t start, len;
                        int32_t pid;
                        int16_t type, whence;
                    } *lock_info = (void *)address_inout[2];

                    lock_info->type = 2;
                    return 0;
                }
                default:
                    return 0;
            }
        }
        case 54: {
            MacFile *entry = fd_get((int)address_inout[0]);
            if (!entry) {
                return -MAC_EBADF;
            }
            uint32_t request = (uint32_t)address_inout[1];
            if (request == 0x40087468) {
                if (entry->type != FD_CONSOLE) {
                    return -MAC_ENOTTY;
                }
                uint16_t *window_size = (void *)address_inout[2];
                window_size[0] = 50;
                window_size[1] = 160;
                window_size[2] = window_size[3] = 0;
                return 0;
            }
            if (request == 0x40487413) {
                return entry->type == FD_CONSOLE ? 0 : -MAC_ENOTTY;
            }
            if (request == 0x8004667e) {
                int is_on = *(int *)address_inout[2];
                entry->flags = is_on ? entry->flags | MAC_O_NONBLOCK : entry->flags & ~MAC_O_NONBLOCK;
                net_set_nonblock((int)address_inout[0], is_on != 0);
                return 0;
            }
            if (request == 0x4004667f) {
                *(int *)address_inout[2] = (int)net_available((int)address_inout[0]);
                return 0;
            }
            if (request == 0x20006601 || request == 0x20006602) {
                return 0;
            }
            return -MAC_ENOTTY;
        }
        case 197: {
            uint64_t addr = address_inout[0], length_value = address_inout[1];
            int protection = (int)address_inout[2], flags = (int)address_inout[3], fd = (int)address_inout[4];
            int64_t offset = (int64_t)address_inout[5];
            int err = 0;
            int anon = (flags & MAC_MAP_ANON) != 0;
            uint64_t value = vm_map(addr, length_value, anon ? protection : (protection | 3),
                                    (flags & MAC_MAP_FIXED) != 0, 1, 0x1000, &err);
            if (!value) {
                return -err;
            }
            if (!anon) {
                MacFile *entry = fd_get(fd);
                if (!entry || entry->type != FD_FILE) {
                    vm_unmap(value, length_value);
                    return -MAC_EBADF;
                }
                if ((flags & MAC_MAP_SHARED) && (protection & MAC_PROT_WRITE)) {
                    LOG_WARNING("mmap: shared writable file mapping of %s is private here", entry->mac_path);
                }
                uint64_t done = 0;
                vm_touch(value, length_value, 1);
                while (done < length_value) {
                    int received = fd_read_host(fd, (uint8_t *)value + done,
                                                length_value - done > 0x4000000 ? 0x4000000 : length_value - done,
                                                offset + (int64_t)done);
                    if (received <= 0) {
                        break;
                    }
                    done += (uint64_t)received;
                }
                if (protection & MAC_PROT_EXEC) {
                    patch_kernel_calls((uint8_t *)value, done, entry->mac_path);
                }
                if ((protection & 7) != 3) {
                    vm_protect(value, length_value, protection);
                }
            }
            LOG_TRACE("mmap(%#llx, %#llx, prot %d, flags %#x, fd %d) = %#llx", (unsigned long long)addr,
                      (unsigned long long)length_value, protection, flags, fd, (unsigned long long)value);
            return (int64_t)value;
        }
        case 73:
            return vm_unmap(address_inout[0], address_inout[1]);
        case 74:
            return vm_protect(address_inout[0], address_inout[1], (int)address_inout[2]);
        case 75:
            return 0;
        case 78: {
            uint64_t pages = (address_inout[1] + GUEST_PAGE - 1) / GUEST_PAGE;
            memset((void *)address_inout[2], 1, pages);
            return 0;
        }
        case 203:
        case 204:
        case 324:
        case 325:
            return 0;
        case 20:
            return g_process_id;
        case 39:
            return 1;
        case 24:
        case 25:
            return 501;
        case 47:
        case 43:
            return 20;
        case 23:
        case 181:
        case 182:
        case 183:
        case 184:
        case 185:
        case 186:
        case 126:
        case 127:
            return 0;
        case 79: {
            if (address_inout[0] >= 1 && address_inout[1]) {
                ((uint32_t *)address_inout[1])[0] = 20;
            }
            return 1;
        }
        case 81:
        case 151:
        case 310:
            return g_process_id;
        case 82:
        case 147:
            return 0;
        case 327:
            return 0;
        case 37: {
            if ((int)address_inout[0] == g_process_id || (int)address_inout[0] == 0) {
                if ((int)address_inout[1] == 0) {
                    return 0;
                }
                LOG_ERROR("macOS process sent itself signal %d", (int)address_inout[1]);
                report_crash("signal via kill()", args->context);
                ExitProcess(128 + (UINT)address_inout[1]);
            }
            return -MAC_ESRCH;
        }
        case 328: {
            if ((int)address_inout[1] == 0) {
                return 0;
            }
            LOG_ERROR("macOS thread raised signal %d (abort)", (int)address_inout[1]);
            report_crash("__pthread_kill", args->context);
            ExitProcess(128 + (UINT)address_inout[1]);
        }
        case 46: {
            int signature = (int)address_inout[0];
            if (signature <= 0 || signature >= 32) {
                return -MAC_EINVAL;
            }
            if (address_inout[2]) {
                memcpy((void *)address_inout[2], g_signal_actions[signature], 16);
            }
            if (address_inout[1]) {
                memcpy(g_signal_actions[signature], (void *)address_inout[1], 24);
            }
            return 0;
        }
        case 48:
        case 329: {
            if (address_inout[2]) {
                *(uint32_t *)address_inout[2] = 0;
            }
            return 0;
        }
        case 52: {
            if (address_inout[0]) {
                *(uint32_t *)address_inout[0] = 0;
            }
            return 0;
        }
        case 53: {
            if (address_inout[1]) {
                uint8_t *bytes = (void *)address_inout[1];
                memset(bytes, 0, 24);
                *(int32_t *)(bytes + 16) = 4;
            }
            return 0;
        }
        case 331:
        case 332:
        case 333:
            return 0;
        case 334:
        case 423: {
            if (address_inout[2]) {
                sleep_nanoseconds((uint64_t)address_inout[4] * 1000000000ull + address_inout[5]);
            } else {
                Sleep(INFINITE);
            }
            return -MAC_ETIMEDOUT;
        }
        case 116: {
            FILETIME file_time;
            GetSystemTimePreciseAsFileTime(&file_time);
            int64_t seconds, nanoseconds;
            filetime_to_mac(file_time, &seconds, &nanoseconds);
            if (address_inout[0]) {
                int64_t *timeout = (int64_t *)address_inout[0];
                timeout[0] = seconds;
                ((int32_t *)timeout)[2] = (int32_t)(nanoseconds / 1000);
            }
            if (address_inout[1]) {
                memset((void *)address_inout[1], 0, 8);
            }
            if (address_inout[2]) {
                *(uint64_t *)address_inout[2] = mach_time_now();
            }
            args->second_result = (uint64_t)(nanoseconds / 1000);
            return 0;
        }
        case 117: {
            memset((void *)address_inout[1], 0, 144);
            FILETIME created, accessed, k, modified;
            GetProcessTimes(GetCurrentProcess(), &created, &accessed, &k, &modified);
            uint64_t user_uuid = ((uint64_t)modified.dwHighDateTime << 32 | modified.dwLowDateTime) / 10,
                     kevent_size = ((uint64_t)k.dwHighDateTime << 32 | k.dwLowDateTime) / 10;
            int64_t *new_position = (int64_t *)address_inout[1];
            new_position[0] = user_uuid / 1000000;
            ((int32_t *)new_position)[2] = (int32_t)(user_uuid % 1000000);
            new_position[2] = kevent_size / 1000000;
            ((int32_t *)new_position)[6] = (int32_t)(kevent_size % 1000000);
            return 0;
        }
        case 194: {
            int64_t *limits = (int64_t *)address_inout[1];
            int result = (int)address_inout[0] & 0xFF;
            if (result == 8) {
                limits[0] = 10240;
                limits[1] = 0x7FFFFFFFFFFFFFFFll;
            } else if (result == 3) {
                limits[0] = 8 << 20;
                limits[1] = 64 << 20;
            } else {
                limits[0] = limits[1] = 0x7FFFFFFFFFFFFFFFll;
            }
            return 0;
        }
        case 195:
            return 0;
        case 89:
            return MAX_FILES;
        case 96:
        case 100:
            return 0;
        case 142:
            memcpy((void *)address_inout[0], machine_uuid(), 16);
            return 0;
        case 157:
        case 158:
        case 345:
        case 346:
            return mac_statfs((void *)address_inout[1]);
        case 347: {
            if (address_inout[0] && address_inout[1] >= 2168) {
                mac_statfs((void *)address_inout[0]);
            }
            return 1;
        }
        case 169:
        case 170: {
            int operation = (int)address_inout[1];
            if (operation == 0 && address_inout[2]) {
                *(uint32_t *)address_inout[2] = 0x26000301;
                return 0;
            }
            if (address_inout[2] && address_inout[3]) {
                memset((void *)address_inout[2], 0, address_inout[3]);
            }
            return operation == 0 ? 0 : -MAC_EINVAL;
        }
        case 177:
            return -MAC_ENOENT;
        case 180:
            return 0;
        case 202:
            return mac_sysctl((int *)address_inout[0], (unsigned)address_inout[1], (void *)address_inout[2],
                              (uint64_t *)address_inout[3], (void *)address_inout[4], address_inout[5]);
        case 274: {
            char buffer[256];
            size_t size = address_inout[1] < 255 ? address_inout[1] : 255;
            memcpy(buffer, (void *)address_inout[0], size);
            buffer[size] = 0;
            if (address_inout[4]) {
                return 0;
            }
            return sysctl_by_name(buffer, (void *)address_inout[2], (uint64_t *)address_inout[3]);
        }
        case 266:
            return -MAC_ENOENT;
        case 530:
            return 0;
        case 268: {
            char buffer[128];
            snprintf(buffer, sizeof buffer, "Local\\\\macload-sem-%s", (const char *)address_inout[0]);
            for (char *text = buffer + 6; *text; text++) {
                if (*text == '/') {
                    *text = '_';
                }
            }
            HANDLE handle = OpenSemaphoreA(SEMAPHORE_ALL_ACCESS, FALSE, buffer);
            if (handle && (address_inout[1] & MAC_O_CREAT) && (address_inout[1] & MAC_O_EXCL)) {
                CloseHandle(handle);
                return -MAC_EEXIST;
            }
            if (!handle) {
                if (!(address_inout[1] & MAC_O_CREAT)) {
                    return -MAC_ENOENT;
                }
                handle = CreateSemaphoreA(NULL, (LONG)address_inout[3], 0x7FFFFFFF, buffer);
                if (!handle) {
                    return -MAC_EINVAL;
                }
            }
            HANDLE *handle_slot = allocate(1, 16);
            *handle_slot = handle;
            return (int64_t)handle_slot;
        }
        case 269:
            CloseHandle(*(HANDLE *)address_inout[0]);
            free((void *)address_inout[0]);
            return 0;
        case 270:
            return 0;
        case 271:
        case 420:
            WaitForSingleObject(*(HANDLE *)address_inout[0], INFINITE);
            return 0;
        case 272:
            return WaitForSingleObject(*(HANDLE *)address_inout[0], 0) == WAIT_OBJECT_0 ? 0 : -MAC_EAGAIN;
        case 273:
            ReleaseSemaphore(*(HANDLE *)address_inout[0], 1, NULL);
            return 0;
        case 286:
            return -MAC_ESRCH;
        case 357: {
            uint8_t *bytes = (void *)address_inout[0];
            memset(bytes, 0, address_inout[1] < 48 ? address_inout[1] : 48);
            if (address_inout[1] >= 48) {
                uint32_t ioctl_value = 501;
                memcpy(bytes, &ioctl_value, 4);
                ioctl_value = 100;
                memcpy(bytes + 36, &ioctl_value, 4);
                uint64_t file_flags = 0x6030;
                memcpy(bytes + 40, &file_flags, 8);
            }
            return 0;
        }
        case 2: {
            char name[64];
            int count = snprintf(name, sizeof name, "macload.crash-handler.%d", g_process_id);

            struct {
                uint64_t token;
                uint32_t len;
                char name[64];
            } __attribute__((packed)) handshake = {0x6d61636c6f616421ull, (uint32_t)count, {0}};

            memcpy(handshake.name, name, (size_t)count);
            LOG_WARNING("fork: helper process not started (crash uploads are unavailable)");
            publish_service(name);
            if (!set_helper_answer(&handshake, 12 + count)) {
                return -MAC_EAGAIN;
            }
            args->second_result = 0;
            return g_process_id + 1;
        }
        case 7:
            if (address_inout[1]) {
                *(int *)address_inout[1] = 0;
            }
            return (int)address_inout[0] > 0 ? (int64_t)address_inout[0] : -MAC_ECHILD;
        case 131:
            return 0;
        case 294: {
            if (address_inout[0] == ~0ull) {
                return 0;
            }
            if (address_inout[0]) {
                *(uint64_t *)address_inout[0] = (uint64_t)g_cache_base;
            }
            return 0;
        }
        case 336: {
            int call = (int)address_inout[0], flavor = (int)address_inout[2];
            if (call == 2 && flavor == 11 && address_inout[4]) {
                int length = snprintf((char *)address_inout[4], address_inout[5], "%s", g_mac_exe_path);
                return length;
            }
            if (call == 2 && (flavor == 3 || flavor == 13) && address_inout[4]) {
                memset((void *)address_inout[4], 0, address_inout[5]);
                uint32_t *words = (void *)address_inout[4];
                if (flavor == 13) {
                    words[0] = (uint32_t)g_process_id;
                    words[1] = 1;
                } else {
                    words[3] = (uint32_t)g_process_id;
                    words[4] = 1;
                }
                return (int64_t)address_inout[5];
            }
            if (call == 2 && flavor == 17 && address_inout[4] && address_inout[5] >= 56) {
                uint8_t *cursor = (void *)address_inout[4];
                memset(cursor, 0, 56);
                uint64_t user_value = (uint64_t)g_process_id + 100000, process_unique = 1;
                uint32_t ioctl_value = 1;
                for (int i = 0; i < 16; i++) {
                    cursor[i] = (uint8_t)(g_process_id >> (i & 3) * 8 ^ i * 29);
                }
                memcpy(cursor + 16, &user_value, 8);
                memcpy(cursor + 24, &process_unique, 8);
                memcpy(cursor + 32, &ioctl_value, 4);
                return 56;
            }
            if (call == 5) {
                if (flavor == 2 && address_inout[4]) {
                    wchar_t name_text[65];
                    char buffer[65];
                    size_t size = address_inout[5] < 64 ? address_inout[5] : 64;
                    memcpy(buffer, (void *)address_inout[4], size);
                    buffer[size] = 0;
                    MultiByteToWideChar(CP_UTF8, 0, buffer, -1, name_text, 65);
                    SetThreadDescription(GetCurrentThread(), name_text);
                }
                return 0;
            }
            LOG_TRACE("proc_info call %d flavor %d unsupported", call, flavor);
            return -MAC_ENOTSUP;
        }
        case 360:
            return sys_bsdthread_create(args);
        case 361:
            return sys_bsdthread_terminate(args);
        case 366:
            return sys_bsdthread_register(args);
        case 367:
            return sys_workq_open(args);
        case 368:
            return sys_workq_kernreturn(args);
        case 372:
            return sys_thread_selfid();
        case 478:
            return sys_bsdthread_ctl(args);
        case 515:
            return sys_ulock_wait(args, 0);
        case 544:
            return sys_ulock_wait(args, 1);
        case 516:
            return sys_ulock_wake(args);
        case 301:
        case 302:
        case 303:
        case 304:
        case 305:
        case 306:
        case 307:
        case 308:
        case 309:
        case 312:
        case 297:
        case 298:
        case 299:
        case 300:
            return sys_psynch(number, args);
        case 362: {
            int64_t queue_result = kqueue_create();
            if (queue_result < 0) {
                return queue_result;
            }
            int fd = fd_allocate(0);
            if (fd < 0) {
                return fd;
            }
            g_open_files[fd] = (MacFile){.type = FD_KQUEUE, .slot = (int)queue_result};
            return fd;
        }
        case 363:
        case 369:
        case 374:
        case 375:
            return sys_kqueue(number, args);
        case 483:
            if (address_inout[1] && address_inout[2] >= 4) {
                *(uint32_t *)address_inout[1] = 0;
            }
            return 0;
        case 500:
            BCryptGenRandom(NULL, (PUCHAR)address_inout[0], (ULONG)address_inout[1], BCRYPT_USE_SYSTEM_PREFERRED_RNG);
            return 0;
        case 520:
        case 521: {
            const char *reason = number == 521 ? (const char *)address_inout[4] : (const char *)address_inout[5];
            LOG_ERROR("macOS %s: namespace %llu code %#llx reason: %s",
                      number == 521 ? "abort_with_payload" : "terminate_with_payload",
                      (unsigned long long)(number == 521 ? address_inout[0] : address_inout[1]),
                      (unsigned long long)(number == 521 ? address_inout[1] : address_inout[2]),
                      reason ? reason : "(none)");
            report_crash("abort_with_payload", args->context);
            ExitProcess(134);
        }
        case 529: {
            LOG_WARNING("os_fault_with_payload: %s", address_inout[4] ? (const char *)address_inout[4] : "(no reason)");
            return 0;
        }
        case 381: {
            if (address_inout[0] && !strcmp((const char *)address_inout[0], "AMFI") && address_inout[1] == 0x5A) {
                uint64_t *out = ((uint64_t **)address_inout[2])[1];
                if (out) {
                    *out = 0x1 | 0x8 | 0x10 | 0x40;
                }
                return 0;
            }
            LOG_TRACE("__mac_syscall %s %lld", address_inout[0] ? (const char *)address_inout[0] : "?",
                      (long long)address_inout[1]);
            return -MAC_ENOSYS;
        }
        case 322:
        case 323:
        case 440:
        case 534:
        case 535:
        case 494:
        case 499:
        case 458:
        case 459:
        case 373:
            if (number == 534) {
                return 4ll << 30;
            }
            return (number == 322 || number == 323 || number == 440 || number == 535) ? 0 : -MAC_ENOTSUP;
        case 42: {
            HANDLE ready, w;
            if (!CreatePipe(&ready, &w, 0, 65536)) {
                return -MAC_EMFILE;
            }
            int pipe_read_fd = fd_allocate(0);
            g_open_files[pipe_read_fd] = (MacFile){.type = FD_PIPE, .handle = ready};
            int pipe_write_fd = fd_allocate(0);
            g_open_files[pipe_write_fd] = (MacFile){.type = FD_PIPE, .handle = w};
            args->second_result = (uint64_t)pipe_write_fd;
            return pipe_read_fd;
        }
        case 427: {
            MacFile *entry = fd_get((int)address_inout[1]);
            (void)entry;
            return -MAC_ENOTSUP;
        }
        case 220:
            return mac_getattrlist((const char *)address_inout[0], -2, (AttributeList *)address_inout[1],
                                   (void *)address_inout[2], address_inout[3], address_inout[4]);
        case 228: {
            MacFile *entry = fd_get((int)address_inout[0]);
            if (!entry || !entry->mac_path) {
                return -MAC_EBADF;
            }
            return mac_getattrlist(entry->mac_path, -2, (AttributeList *)address_inout[1], (void *)address_inout[2],
                                   address_inout[3], address_inout[4]);
        }
        case 476:
            return mac_getattrlist((const char *)address_inout[1], (int)address_inout[0],
                                   (AttributeList *)address_inout[2], (void *)address_inout[3], address_inout[4],
                                   address_inout[5]);
        case 461:
            return mac_getattrlistbulk((int)address_inout[0], (AttributeList *)address_inout[1],
                                       (uint8_t *)address_inout[2], address_inout[3], address_inout[4]);
        case 221:
        case 229:
        case 524:
            return 0;
        case 234:
        case 235:
        case 240:
        case 241:
            return -MAC_ENOATTR;
        case 236:
        case 237:
        case 238:
        case 239:
            return 0;
        case 444:
            return 0;
        case 430:
        case 431:
            return -MAC_ENOTSUP;
        case 522:
        case 501:
        case 502:
        case 523:
            return -MAC_EPERM;
    }
    if (number >= 0 && number < 1024 && !g_warned[number]) {
        g_warned[number] = 1;
        LOG_WARNING("BSD syscall %d unimplemented (args %#llx %#llx %#llx) from %s", number,
                    (unsigned long long)address_inout[0], (unsigned long long)address_inout[1],
                    (unsigned long long)address_inout[2], ({
                        static char more_text[256];
                        describe_address(((uint64_t *)args->context->Rsp)[0], more_text, sizeof more_text);
                    }));
    }
    return -MAC_ENOSYS;
}
