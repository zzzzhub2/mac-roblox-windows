#pragma once

enum { FD_FREE = 0, FD_FILE, FD_DIR, FD_CONSOLE, FD_NULL, FD_RANDOM, FD_KQUEUE, FD_PIPE, FD_SOCKET };

typedef struct {
    int type, flags, cloexec;
    HANDLE handle;
    char *mac_path;
    WIN32_FIND_DATAW find_data;
    HANDLE find;
    int find_done, has_entry, link_position, is_link;
    uint64_t folder_position;
    int slot;
} MacFile;

MacFile *fd_get(int fd);
int fd_create(int type);

int net_handles(int count);
int64_t net_syscall(int number, SyscallArgs *args);
int64_t net_read(int fd, void *data, uint64_t size);
int64_t net_write(int fd, const void *data, uint64_t size);
int64_t net_available(int fd);
int net_ready(int fd, int want);
void net_close(HANDLE handle);
void net_set_nonblock(int fd, int is_on);
