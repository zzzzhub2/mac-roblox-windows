#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#include <winsock2.h>
#include <ws2tcpip.h>
#include <afunix.h>
#include "kernel.h"
#include "functions.h"
#include "mac_libraries.h"
#include "mac_file.h"

#define TO_ULL(x) ((unsigned long long)(x))
#define MAC_AF_INET6 30
#define MAC_NONBLOCK 0x4
#define MAC_MSG_DONTWAIT 0x80
#define MAC_SOL_SOCKET 0xFFFF

static int net_errno(void) {
    int error = WSAGetLastError();
    switch (error) {
        case WSAEWOULDBLOCK:
            return MAC_EAGAIN;
        case WSAEINPROGRESS:
            return MAC_EINPROGRESS;
        case WSAEALREADY:
            return MAC_EALREADY;
        case WSAENOTSOCK:
            return MAC_ENOTSOCK;
        case WSAEMSGSIZE:
            return MAC_EMSGSIZE;
        case WSAENOPROTOOPT:
            return MAC_ENOPROTOOPT;
        case WSAEPROTONOSUPPORT:
            return MAC_EPROTONOSUPPORT;
        case WSAEOPNOTSUPP:
            return MAC_ENOTSUP;
        case WSAEAFNOSUPPORT:
            return MAC_EAFNOSUPPORT;
        case WSAEADDRINUSE:
            return MAC_EADDRINUSE;
        case WSAEADDRNOTAVAIL:
            return MAC_EADDRNOTAVAIL;
        case WSAENETUNREACH:
        case WSAENETDOWN:
            return MAC_ENETUNREACH;
        case WSAECONNABORTED:
            return MAC_ECONNABORTED;
        case WSAECONNRESET:
            return MAC_ECONNRESET;
        case WSAENOBUFS:
            return MAC_ENOBUFS;
        case WSAEISCONN:
            return MAC_EISCONN;
        case WSAENOTCONN:
            return MAC_ENOTCONN;
        case WSAETIMEDOUT:
            return MAC_ETIMEDOUT;
        case WSAECONNREFUSED:
            return MAC_ECONNREFUSED;
        case WSAEHOSTUNREACH:
            return MAC_EHOSTUNREACH;
        case WSAESHUTDOWN:
            return MAC_EPIPE;
        case WSAEINVAL:
            return MAC_EINVAL;
        case WSAEACCES:
            return MAC_EACCES;
        case WSAEFAULT:
            return MAC_EFAULT;
    }
    return MAC_EIO;
}

static void start_network(void) {
    static LONG done;
    if (!InterlockedExchange(&done, 1)) {
        WSADATA winsock_data;
        WSAStartup(MAKEWORD(2, 2), &winsock_data);
    }
}

static int address_from_mac(const uint8_t *bytes, uint32_t length, struct sockaddr_storage *address) {
    memset(address, 0, sizeof *address);
    if (!bytes || length < 2) {
        return 0;
    }
    if (length > sizeof *address) {
        length = sizeof *address;
    }
    memcpy(address, bytes, length);
    uint16_t family = bytes[1] == MAC_AF_INET6 ? AF_INET6 : bytes[1];
    memcpy(address, &family, 2);
    return family == AF_INET    ? (int)sizeof(struct sockaddr_in)
           : family == AF_INET6 ? (int)sizeof(struct sockaddr_in6)
                                : (int)length;
}

static void address_to_mac(const struct sockaddr_storage *address, int windows_length, uint8_t *mac_address,
                           uint32_t *length_out) {
    if (!mac_address || !length_out) {
        return;
    }
    uint8_t bytes[sizeof *address];
    memcpy(bytes, address, sizeof bytes);
    bytes[0] = (uint8_t)windows_length;
    bytes[1] = address->ss_family == AF_INET6 ? MAC_AF_INET6 : (uint8_t)address->ss_family;
    memcpy(mac_address, bytes, (uint32_t)windows_length < *length_out ? (uint32_t)windows_length : *length_out);
    *length_out = (uint32_t)windows_length;
}

static int translate_socket_option(int level, int option, int *windows_level, int *windows_option) {
    *windows_level = level;
    *windows_option = option;
    if (level == MAC_SOL_SOCKET) {
        *windows_level = SOL_SOCKET;
        switch (option) {
            case 0x4:
                *windows_option = SO_REUSEADDR;
                return 1;
            case 0x8:
                *windows_option = SO_KEEPALIVE;
                return 1;
            case 0x20:
                *windows_option = SO_BROADCAST;
                return 1;
            case 0x80:
            case 0x1080:
                *windows_option = SO_LINGER;
                return 1;
            case 0x1001:
                *windows_option = SO_SNDBUF;
                return 1;
            case 0x1002:
                *windows_option = SO_RCVBUF;
                return 1;
            case 0x1005:
                *windows_option = SO_SNDTIMEO;
                return 2;
            case 0x1006:
                *windows_option = SO_RCVTIMEO;
                return 2;
            case 0x1007:
                *windows_option = SO_ERROR;
                return 1;
            case 0x1008:
                *windows_option = SO_TYPE;
                return 1;
        }
        return 0;
    }
    if (level == IPPROTO_TCP) {
        if (option == 1) {
            *windows_option = TCP_NODELAY;
            return 1;
        }
        if (option == 0x10) {
            *windows_option = TCP_KEEPIDLE;
            return 1;
        }
        return 0;
    }
    if (level == IPPROTO_IPV6) {
        if (option == 27) {
            *windows_option = IPV6_V6ONLY;
            return 1;
        }
        return 0;
    }
    if (level == IPPROTO_IP) {
        if (option == 4) {
            *windows_option = IP_TTL;
            return 1;
        }
        if (option == 28) {
            *windows_option = IP_DONTFRAGMENT;
            return 1;
        }
        return 0;
    }
    return 0;
}

static int64_t create_socket_fd(SOCKET socket_handle, int flags) {
    int fd = fd_create(FD_SOCKET);
    if (fd < 0) {
        closesocket(socket_handle);
        return fd;
    }
    MacFile *entry = fd_get(fd);
    entry->handle = (HANDLE)socket_handle;
    entry->flags = 2 | flags;
    return fd;
}

static SOCKET get_socket(int fd) {
    MacFile *entry = fd_get(fd);
    return entry && entry->type == FD_SOCKET ? (SOCKET)entry->handle : INVALID_SOCKET;
}

void net_set_nonblock(int fd, int is_on) {
    SOCKET socket_handle = get_socket(fd);
    u_long mode = (u_long)is_on;
    if (socket_handle != INVALID_SOCKET) {
        ioctlsocket(socket_handle, FIONBIO, &mode);
    }
}

void net_close(HANDLE handle) {
    closesocket((SOCKET)handle);
}

int64_t net_available(int fd) {
    u_long available = 0;
    SOCKET socket_handle = get_socket(fd);
    if (socket_handle == INVALID_SOCKET || ioctlsocket(socket_handle, FIONREAD, &available)) {
        return 0;
    }
    return available;
}

static int would_block(SOCKET socket_handle, int flags, short events) {
    if (!(flags & MAC_MSG_DONTWAIT)) {
        return 0;
    }
    WSAPOLLFD poll_entry = {socket_handle, events, 0};
    return WSAPoll(&poll_entry, 1, 0) == 0;
}

static struct {
    SOCKET s;
    int at, n;
    char b[128];
} g_helper_answer = {.s = INVALID_SOCKET};

static int64_t receive_from_socket(int fd, void *buffer, uint64_t length, int flags, uint8_t *from,
                                   uint32_t *flags_out) {
    SOCKET socket_handle = get_socket(fd);
    if (socket_handle == INVALID_SOCKET) {
        return -MAC_ENOTSOCK;
    }
    if (socket_handle == g_helper_answer.s && g_helper_answer.at < g_helper_answer.n) {
        int count = g_helper_answer.n - g_helper_answer.at;
        if ((uint64_t)count > length) {
            count = (int)length;
        }
        vm_touch((uint64_t)buffer, length, 1);
        memcpy(buffer, g_helper_answer.b + g_helper_answer.at, count);
        if (!(flags & 0x2)) {
            g_helper_answer.at += count;
        }
        if (g_helper_answer.at == g_helper_answer.n) {
            g_helper_answer.s = INVALID_SOCKET;
        }
        if (flags_out) {
            *flags_out = 0;
        }
        return count;
    }
    if (would_block(socket_handle, flags, POLLIN)) {
        return -MAC_EAGAIN;
    }
    vm_touch((uint64_t)buffer, length, 1);
    struct sockaddr_storage address;
    int address_length = sizeof address;
    memset(&address, 0, sizeof address);
    int windows_flags = (flags & 0x2 ? MSG_PEEK : 0) | (flags & 0x1 ? MSG_OOB : 0) | (flags & 0x40 ? MSG_WAITALL : 0);
    int result = recvfrom(socket_handle, buffer, length > 0x7FFFFFFF ? 0x7FFFFFFF : (int)length, windows_flags,
                          (struct sockaddr *)&address, &address_length);
    if (result < 0) {
        int error = WSAGetLastError();
        if (error == WSAEMSGSIZE) {
            result = (int)length;
        } else {
            return -net_errno();
        }
    }
    if (from && address_length > 0 && address.ss_family) {
        address_to_mac(&address, address_length, from, flags_out);
    } else if (flags_out) {
        *flags_out = 0;
    }
    return result;
}

static int64_t send_to_socket(int fd, const void *buffer, uint64_t length, int flags, const uint8_t *target,
                              uint32_t address_length) {
    SOCKET socket_handle = get_socket(fd);
    if (socket_handle == INVALID_SOCKET) {
        return -MAC_ENOTSOCK;
    }
    if (would_block(socket_handle, flags, POLLOUT)) {
        return -MAC_EAGAIN;
    }
    struct sockaddr_storage address;
    int address_length_value = target ? address_from_mac(target, address_length, &address) : 0,
        count = length > 0x7FFFFFFF ? 0x7FFFFFFF : (int)length;
    int result = address_length_value
                     ? sendto(socket_handle, buffer, count, 0, (struct sockaddr *)&address, address_length_value)
                     : send(socket_handle, buffer, count, 0);
    return result < 0 ? -net_errno() : result;
}

int64_t net_read(int fd, void *data, uint64_t size) {
    return receive_from_socket(fd, data, size, 0, NULL, NULL);
}

int64_t net_write(int fd, const void *data, uint64_t size) {
    return send_to_socket(fd, data, size, 0, NULL, 0);
}

typedef struct {
    uint64_t name;
    uint32_t name_length, p0;
    uint64_t buffers;
    int32_t buffer_count, p1;
    uint64_t control;
    uint32_t control_length;
    int32_t flags;
} MacMessage;

static int64_t handle_socket_message(int fd, MacMessage *message, int flags, int out) {
    struct {
        void *b;
        uint64_t l;
    } *vectors = (void *)message->buffers;

    uint64_t total = 0;
    for (int i = 0; i < message->buffer_count; i++) {
        total += vectors[i].l;
    }
    if (total > (8u << 20)) {
        total = 8u << 20;
    }
    uint8_t small[4096], *bytes = total <= sizeof small ? small : malloc(total);
    int64_t value;
    if (out) {
        uint64_t object = 0;
        for (int i = 0; i < message->buffer_count && object < total; i++) {
            uint64_t size = vectors[i].l < total - object ? vectors[i].l : total - object;
            memcpy(bytes + object, vectors[i].b, size);
            object += size;
        }
        value = send_to_socket(fd, bytes, total, flags, (uint8_t *)message->name, message->name_length);
    } else {
        uint32_t name_length = message->name_length;
        value =
            receive_from_socket(fd, bytes, total, flags, (uint8_t *)message->name, message->name ? &name_length : NULL);
        message->name_length = name_length;
        uint64_t object = 0;
        for (int i = 0; value > 0 && i < message->buffer_count && object < (uint64_t)value; i++) {
            uint64_t size = vectors[i].l < (uint64_t)value - object ? vectors[i].l : (uint64_t)value - object;
            memcpy(vectors[i].b, bytes + object, size);
            object += size;
        }
        message->control_length = 0;
        message->flags = 0;
    }
    if (bytes != small) {
        free(bytes);
    }
    return value;
}

static struct {
    DWORD tid;
    SOCKET r;
} g_socket_pairs[64];

static volatile LONG g_pair_count;

int set_helper_answer(const void *data, int count) {
    LONG end = g_pair_count;
    DWORD thread_id = GetCurrentThreadId();
    if (count > (int)sizeof g_helper_answer.b) {
        return 0;
    }
    for (LONG i = end - 1; i >= 0 && i > end - 64; i--) {
        if (g_socket_pairs[i & 63].tid == thread_id) {
            memcpy(g_helper_answer.b, data, count);
            g_helper_answer.at = 0;
            g_helper_answer.n = count;
            g_helper_answer.s = g_socket_pairs[i & 63].r;
            return 1;
        }
    }
    return 0;
}

static int64_t create_socket_pair(int *out);

static DWORD WINAPI socket_pair_noise_thread(LPVOID context) {
    int pair[2];
    (void)context;
    create_socket_pair(pair);
    return 0;
}

static int64_t create_socket_pair(int *out) {
    SOCKET socket_handle = socket(AF_INET, SOCK_STREAM, 0), first = INVALID_SOCKET, second = INVALID_SOCKET;
    struct sockaddr_in local_address = {.sin_family = AF_INET, .sin_addr.s_addr = htonl(INADDR_LOOPBACK)};
    int local_length = sizeof local_address;
    if (socket_handle == INVALID_SOCKET || bind(socket_handle, (void *)&local_address, local_length) ||
        listen(socket_handle, 1) || getsockname(socket_handle, (void *)&local_address, &local_length)) {
        goto bad;
    }
    first = socket(AF_INET, SOCK_STREAM, 0);
    if (first == INVALID_SOCKET || connect(first, (void *)&local_address, local_length) ||
        (second = accept(socket_handle, 0, 0)) == INVALID_SOCKET) {
        goto bad;
    }
    closesocket(socket_handle);
    int enabled = 1;
    setsockopt(first, IPPROTO_TCP, TCP_NODELAY, (char *)&enabled, 4);
    setsockopt(second, IPPROTO_TCP, TCP_NODELAY, (char *)&enabled, 4);
    out[0] = (int)create_socket_fd(first, 0);
    out[1] = (int)create_socket_fd(second, 0);
    LONG k = InterlockedIncrement(&g_pair_count) - 1;
    g_socket_pairs[k & 63].r = first;
    g_socket_pairs[k & 63].tid = GetCurrentThreadId();

    static volatile LONG busy;
    if (getenv("ROBLOX_TEST_SOCKET_RACE") && !InterlockedExchange(&busy, 1)) {
        HANDLE handle = CreateThread(NULL, 0, socket_pair_noise_thread, NULL, 0, NULL);
        WaitForSingleObject(handle, 5000);
        CloseHandle(handle);
        busy = 0;
    }
    return 0;
bad:;
    int error = net_errno();
    if (socket_handle != INVALID_SOCKET) {
        closesocket(socket_handle);
    }
    if (first != INVALID_SOCKET) {
        closesocket(first);
    }
    return -error;
}

int net_ready(int fd, int want) {
    MacFile *entry = fd_get(fd);
    if (!entry) {
        return 0x20;
    }
    if (entry->type == FD_SOCKET) {
        WSAPOLLFD poll_entry = {(SOCKET)entry->handle,
                                (SHORT)((want & 0x41 ? POLLRDNORM : 0) | (want & 0x4 ? POLLWRNORM : 0)), 0};
        if (WSAPoll(&poll_entry, 1, 0) <= 0) {
            return 0;
        }
        int result = 0;
        if (poll_entry.revents & (POLLRDNORM | POLLHUP)) {
            result |= want & 0x41;
        }
        if (poll_entry.revents & POLLWRNORM) {
            result |= 0x4;
        }
        if (poll_entry.revents & POLLERR) {
            result |= 0x8 | (want & 0x45);
        }
        if (poll_entry.revents & POLLHUP) {
            result |= 0x10;
        }
        return result;
    }
    if (entry->type == FD_PIPE) {
        DWORD length = 0;
        int result = want & 0x4;
        if (want & 0x41) {
            if (!PeekNamedPipe(entry->handle, 0, 0, 0, &length, 0)) {
                if (GetLastError() == ERROR_BROKEN_PIPE) {
                    result |= 0x10 | (want & 0x41);
                }
            } else if (length) {
                result |= want & 0x41;
            }
        }
        return result;
    }
    if (entry->type == FD_CONSOLE) {
        return want & 0x4;
    }
    return want & 0x45;
}

static int64_t mac_poll(uint8_t *bytes, uint32_t count, int milliseconds) {
    ULONGLONG end = milliseconds < 0 ? ~0ull : GetTickCount64() + (ULONGLONG)milliseconds;
    for (int spin = 0;; spin++) {
        int ready_count = 0;
        for (uint32_t i = 0; i < count; i++) {
            int fd = *(int *)(bytes + i * 8);
            short events = *(short *)(bytes + i * 8 + 4), *returned_events = (short *)(bytes + i * 8 + 6);
            *returned_events = fd < 0 ? 0 : (short)net_ready(fd, events);
            if (*returned_events) {
                ready_count++;
            }
        }
        if (ready_count || GetTickCount64() >= end) {
            return ready_count;
        }
        Sleep(spin < 50 ? 1 : 4);
    }
}

static int64_t mac_select(int count, uint32_t *read_set, uint32_t *w, uint32_t *error_set, int64_t *timeout) {
    uint32_t wanted_read[32] = {0}, wanted_write[32] = {0};
    int words = (count + 31) / 32;
    if (words > 32) {
        words = 32;
    }
    if (read_set) {
        memcpy(wanted_read, read_set, words * 4);
    }
    if (w) {
        memcpy(wanted_write, w, words * 4);
    }
    ULONGLONG end =
        timeout ? GetTickCount64() + (ULONGLONG)(timeout[0] * 1000 + ((int32_t *)timeout)[2] / 1000) : ~0ull;
    for (;;) {
        int ready_count = 0;
        uint32_t ready_read[32] = {0}, ready_write[32] = {0};
        for (int i = 0; i < count && i < 1024; i++) {
            int want = (wanted_read[i / 32] >> (i % 32) & 1 ? 1 : 0) | (wanted_write[i / 32] >> (i % 32) & 1 ? 4 : 0);
            if (!want) {
                continue;
            }
            int ready_events = net_ready(i, want);
            if (ready_events & 0x20) {
                return -MAC_EBADF;
            }
            if (ready_events & 0x11 && want & 1) {
                ready_read[i / 32] |= 1u << (i % 32);
                ready_count++;
            }
            if (ready_events & 0xC && want & 4) {
                ready_write[i / 32] |= 1u << (i % 32);
                ready_count++;
            }
        }
        if (ready_count || GetTickCount64() >= end) {
            if (read_set) {
                memcpy(read_set, ready_read, words * 4);
            }
            if (w) {
                memcpy(w, ready_write, words * 4);
            }
            if (error_set) {
                memset(error_set, 0, words * 4);
            }
            return ready_count;
        }
        Sleep(1);
    }
}

int net_handles(int count) {
    switch (count) {
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 93:
        case 97:
        case 98:
        case 104:
        case 105:
        case 106:
        case 118:
        case 133:
        case 134:
        case 135:
        case 230:
        case 401:
        case 402:
        case 403:
        case 404:
        case 407:
        case 409:
        case 413:
        case 417:
        case 447:
            return 1;
    }
    return 0;
}

int64_t net_syscall(int number, SyscallArgs *args) {
    uint64_t *address_inout = args->a;
    int fd = (int)address_inout[0];
    start_network();
    switch (number) {
        case 97: {
            int family = address_inout[0] == MAC_AF_INET6 ? AF_INET6 : (int)address_inout[0];
            if (family != AF_INET && family != AF_INET6 && family != AF_UNIX) {
                return -MAC_EAFNOSUPPORT;
            }
            SOCKET k = WSASocketW(family, (int)address_inout[1], (int)address_inout[2], NULL, 0, WSA_FLAG_OVERLAPPED);
            if (k == INVALID_SOCKET) {
                return -net_errno();
            }
            if (address_inout[1] == SOCK_DGRAM) {
                BOOL disabled = FALSE;
                DWORD bytes_read;
                WSAIoctl(k, _WSAIOW(IOC_VENDOR, 12), &disabled, sizeof disabled, 0, 0, &bytes_read, 0, 0);
            }
            return create_socket_fd(k, 0);
        }
        case 135:
            return create_socket_pair((int *)address_inout[3]);
        case 98:
        case 409: {
            SOCKET k = get_socket(fd);
            if (k == INVALID_SOCKET) {
                return -MAC_ENOTSOCK;
            }
            struct sockaddr_storage address;
            int listener = address_from_mac((uint8_t *)address_inout[1], (uint32_t)address_inout[2], &address);
            if (address.ss_family == AF_UNIX) {
                LOG_TRACE("connect to local socket %s refused", (char *)address_inout[1] + 2);
                return -MAC_ENOENT;
            }
            char address_text[64] = "";
            DWORD integer_length = sizeof address_text;
            WSAAddressToStringA((struct sockaddr *)&address, (DWORD)listener, NULL, address_text, &integer_length);
            LOG_TRACE("net: connect fd %d to %s", fd, address_text);
            if (!connect(k, (struct sockaddr *)&address, listener)) {
                return 0;
            }
            return WSAGetLastError() == WSAEWOULDBLOCK ? -MAC_EINPROGRESS : -net_errno();
        }
        case 447: {
            uint8_t *bytes = (uint8_t *)address_inout[1];
            SOCKET k = get_socket(fd);
            if (k == INVALID_SOCKET) {
                return -MAC_ENOTSOCK;
            }
            struct sockaddr_storage address;
            int listener = address_from_mac(*(uint8_t **)(bytes + 24), *(uint32_t *)(bytes + 32), &address);
            if (address_inout[6]) {
                *(uint64_t *)address_inout[6] = 0;
            }
            if (!connect(k, (struct sockaddr *)&address, listener)) {
                return 0;
            }
            return WSAGetLastError() == WSAEWOULDBLOCK ? -MAC_EINPROGRESS : -net_errno();
        }
        case 104: {
            struct sockaddr_storage address;
            int listener = address_from_mac((uint8_t *)address_inout[1], (uint32_t)address_inout[2], &address);
            return bind(get_socket(fd), (struct sockaddr *)&address, listener) ? -net_errno() : 0;
        }
        case 106:
            return listen(get_socket(fd), (int)address_inout[1]) ? -net_errno() : 0;
        case 30:
        case 404: {
            struct sockaddr_storage address;
            int listener = sizeof address;
            SOCKET k = accept(get_socket(fd), (struct sockaddr *)&address, &listener);
            if (k == INVALID_SOCKET) {
                return -net_errno();
            }
            address_to_mac(&address, listener, (uint8_t *)address_inout[1], (uint32_t *)address_inout[2]);
            return create_socket_fd(k, 0);
        }
        case 31:
        case 32: {
            struct sockaddr_storage address;
            int listener = sizeof address;
            memset(&address, 0, sizeof address);
            if (number == 31 ? getpeername(get_socket(fd), (struct sockaddr *)&address, &listener)
                             : getsockname(get_socket(fd), (struct sockaddr *)&address, &listener)) {
                return -net_errno();
            }
            address_to_mac(&address, listener, (uint8_t *)address_inout[1], (uint32_t *)address_inout[2]);
            return 0;
        }
        case 105: {
            int listener, option_name,
                k = translate_socket_option((int)address_inout[1], (int)address_inout[2], &listener, &option_name);
            if (get_socket(fd) == INVALID_SOCKET) {
                return -MAC_ENOTSOCK;
            }
            if (!k) {
                return 0;
            }
            if (k == 2) {
                int64_t *timeout = (int64_t *)address_inout[3];
                DWORD milliseconds = (DWORD)(timeout[0] * 1000 + ((int32_t *)timeout)[2] / 1000);
                return setsockopt(get_socket(fd), listener, option_name, (char *)&milliseconds, 4) ? -net_errno() : 0;
            }
            if (option_name == SO_LINGER && listener == SOL_SOCKET) {
                int32_t *linger_values = (int32_t *)address_inout[3];
                struct linger linger_option = {(u_short)linger_values[0], (u_short)linger_values[1]};
                return setsockopt(get_socket(fd), listener, option_name, (char *)&linger_option, sizeof linger_option)
                           ? -net_errno()
                           : 0;
            }
            return setsockopt(get_socket(fd), listener, option_name, (char *)address_inout[3], (int)address_inout[4])
                       ? -net_errno()
                       : 0;
        }
        case 118: {
            int listener, option_name,
                k = translate_socket_option((int)address_inout[1], (int)address_inout[2], &listener, &option_name);
            uint32_t *length = (uint32_t *)address_inout[4];
            if (get_socket(fd) == INVALID_SOCKET) {
                return -MAC_ENOTSOCK;
            }
            if (k != 1 || option_name == SO_LINGER) {
                if (address_inout[3] && length) {
                    memset((void *)address_inout[3], 0, *length);
                }
                return 0;
            }
            int value = 0, value_length = 4;
            if (getsockopt(get_socket(fd), listener, option_name, (char *)&value, &value_length)) {
                return -net_errno();
            }
            if (listener == SOL_SOCKET && option_name == SO_ERROR && value) {
                WSASetLastError(value);
                value = net_errno();
            }
            if (length && *length >= 4) {
                *(int *)address_inout[3] = value;
                *length = 4;
            }
            return 0;
        }
        case 134:
            return shutdown(get_socket(fd), (int)address_inout[1]) ? -net_errno() : 0;
        case 29:
        case 403:
            return receive_from_socket(fd, (void *)address_inout[1], address_inout[2], (int)address_inout[3],
                                       (uint8_t *)address_inout[4], (uint32_t *)address_inout[5]);
        case 133:
        case 413:
            return send_to_socket(fd, (void *)address_inout[1], address_inout[2], (int)address_inout[3],
                                  (uint8_t *)address_inout[4], (uint32_t)address_inout[5]);
        case 27:
        case 401:
            return handle_socket_message(fd, (MacMessage *)address_inout[1], (int)address_inout[2], 0);
        case 28:
        case 402:
            return handle_socket_message(fd, (MacMessage *)address_inout[1], (int)address_inout[2], 1);
        case 230:
        case 417:
            return mac_poll((uint8_t *)address_inout[0], (uint32_t)address_inout[1], (int)address_inout[2]);
        case 93:
        case 407:
            return mac_select((int)address_inout[0], (uint32_t *)address_inout[1], (uint32_t *)address_inout[2],
                              (uint32_t *)address_inout[3], (int64_t *)address_inout[4]);
    }
    return -MAC_ENOSYS;
}

typedef struct MacAddressInfo {
    int flags, family, socket_type, protocol;
    uint32_t address_length, pad;
    char *canonical_name;
    uint8_t *address;
    struct MacAddressInfo *next;
} MacAddressInfo;

static int mac_resolver_error(int error) {
    switch (error) {
        case WSAHOST_NOT_FOUND:
        case WSANO_DATA:
            return 8;
        case WSATRY_AGAIN:
            return 2;
        case WSANO_RECOVERY:
            return 4;
        case WSAEAFNOSUPPORT:
            return 5;
        case WSATYPE_NOT_FOUND:
            return 9;
        case WSAESOCKTNOSUPPORT:
            return 10;
        case WSAEINVAL:
            return 3;
    }
    return 2;
}

static MAC void hook_freeaddrinfo(MacAddressInfo *info) {
    while (info) {
        MacAddressInfo *entry = info->next;
        free(info);
        info = entry;
    }
}

static MAC int hook_getaddrinfo(const char *host, const char *serv, const MacAddressInfo *hint,
                                MacAddressInfo **results_value) {
    start_network();
    struct addrinfo hints = {0}, *results = NULL;
    if (hint) {
        hints.ai_flags = (hint->flags & 0xC07) | (hint->flags & 0x1000 ? AI_NUMERICSERV : 0);
        hints.ai_family = hint->family == MAC_AF_INET6 ? AF_INET6 : hint->family;
        hints.ai_socktype = hint->socket_type;
        hints.ai_protocol = hint->protocol;
    }
    int error = getaddrinfo(host, serv, &hints, &results);
    LOG_TRACE("net: resolve %s -> %d", host ? host : "(null)", error);
    *results_value = NULL;
    if (error) {
        return mac_resolver_error(error);
    }
    MacAddressInfo **tail = results_value;
    for (struct addrinfo *entry = results; entry; entry = entry->ai_next) {
        if (entry->ai_family != AF_INET && entry->ai_family != AF_INET6) {
            continue;
        }
        MacAddressInfo *info = calloc(1, sizeof *info + sizeof(struct sockaddr_storage) + 256);
        info->flags = hint ? hint->flags : 0;
        info->family = entry->ai_family == AF_INET6 ? MAC_AF_INET6 : AF_INET;
        info->socket_type = entry->ai_socktype;
        info->protocol = entry->ai_protocol;
        info->address = (uint8_t *)(info + 1);
        struct sockaddr_storage address;
        memset(&address, 0, sizeof address);
        memcpy(&address, entry->ai_addr, entry->ai_addrlen);
        info->address_length = sizeof address;
        address_to_mac(&address, (int)entry->ai_addrlen, info->address, &info->address_length);
        if (entry->ai_canonname) {
            info->canonical_name = (char *)(info->address + sizeof address);
            snprintf(info->canonical_name, 256, "%s", entry->ai_canonname);
        }
        *tail = info;
        tail = &info->next;
    }
    freeaddrinfo(results);
    return *results_value ? 0 : 8;
}

static MAC int hook_getnameinfo(const uint8_t *mac_address, uint32_t address_length, char *host, uint32_t host_length,
                                char *serv, uint32_t service_length, int flags) {
    start_network();
    struct sockaddr_storage address;
    int address_length_value = address_from_mac(mac_address, address_length, &address);
    int windows_flags = (flags & 1 ? NI_NOFQDN : 0) | (flags & 2 ? NI_NUMERICHOST : 0) | (flags & 4 ? NI_NAMEREQD : 0) |
                        (flags & 8 ? NI_NUMERICSERV : 0) | (flags & 0x10 ? NI_DGRAM : 0);
    int error = getnameinfo((struct sockaddr *)&address, address_length_value, host, host_length, serv, service_length,
                            windows_flags);
    return error ? mac_resolver_error(error) : 0;
}

void install_network_hooks(void) {
    replace_mac_function(LIBRARY_INFO, "_getaddrinfo", hook_getaddrinfo);
    replace_mac_function(LIBRARY_INFO, "_freeaddrinfo", hook_freeaddrinfo);
    replace_mac_function(LIBRARY_INFO, "_getnameinfo", hook_getnameinfo);
}

#include <iphlpapi.h>

void write_resolv_conf(const char *path) {
    ULONG size = 0;
    GetNetworkParams(NULL, &size);
    FIXED_INFO *network_info = malloc(size + 1024);
    if (GetNetworkParams(network_info, &size) == ERROR_SUCCESS) {
        FILE *file = fopen(path, "w");
        if (file) {
            for (IP_ADDR_STRING *server = &network_info->DnsServerList; server; server = server->Next) {
                if (server->IpAddress.String[0]) {
                    fprintf(file, "nameserver %s\n", server->IpAddress.String);
                }
            }
            fclose(file);
        }
    }
    free(network_info);
}
