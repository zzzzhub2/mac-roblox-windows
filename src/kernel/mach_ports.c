#include "message_reply.h"
#include "functions.h"

enum {
    PK_FREE = 0,
    PK_QUEUE,
    PK_SET,
    PK_TASK,
    PK_THREAD,
    PK_HOST,
    PK_CLOCK,
    PK_SEMA,
    PK_TIMER,
    PK_BOOTSTRAP,
    PK_IOMASTER,
    PK_VOUCHER,
    PK_DEAD,
    PK_WINSERVER,
    PK_MEMORY
};

static const char *const g_port_kinds[] = {"free",     "queue",   "set",  "task",         "thread",
                                           "host",     "clock",   "sema", "timer",        "bootstrap",
                                           "iomaster", "voucher", "dead", "windowserver", "memory"};

typedef struct QueuedMessage {
    struct QueuedMessage *next;
    uint32_t size;
    uint8_t data[];
} QueuedMessage;

typedef struct {
    int kind, has_receive, send_rights, send_once_rights;
    uint64_t context;
    uint32_t queue_limit, sequence;
    QueuedMessage *head, *tail;
    uint32_t port_sets[64];
    int port_set_count;
    uint32_t *members;
    int member_count;
    CONDITION_VARIABLE wake;
    int count;
    uint64_t memory, memory_size;
} MachPort;

#define MAX_PORTS 65536
#define PORT_NAME(i) (((uint32_t)(i) << 8) | 3)
#define PORT_INDEX(n) ((n) >> 8)
static MachPort g_ports[MAX_PORTS];
static uint32_t g_next_port = 2;
static SRWLOCK g_ports_lock = SRWLOCK_INIT;
static uint32_t g_task_port, g_host_port, g_clock_ports[2], g_bootstrap_port, g_iokit_port, g_voucher_port;
#define LOCK_PORTS() AcquireSRWLockExclusive(&g_ports_lock)
#define UNLOCK_PORTS() ReleaseSRWLockExclusive(&g_ports_lock)
#define TO_ULL(x) ((unsigned long long)(x))

static MachPort *get_port(uint32_t name) {
    uint32_t i = PORT_INDEX(name);
    if ((name & 0xFF) != 3 || i == 0 || i >= MAX_PORTS || g_ports[i].kind == PK_FREE) {
        return NULL;
    }
    return &g_ports[i];
}

static uint32_t create_port(int kind) {
    for (uint32_t count = 0; count < MAX_PORTS; count++) {
        uint32_t i = g_next_port++;
        if (g_next_port >= MAX_PORTS) {
            g_next_port = 2;
        }
        if (g_ports[i].kind == PK_FREE) {
            memset(&g_ports[i], 0, sizeof(MachPort));
            g_ports[i].kind = kind;
            g_ports[i].queue_limit = 5;
            g_ports[i].send_rights = 1;
            InitializeConditionVariable(&g_ports[i].wake);
            return PORT_NAME(i);
        }
    }
    stop_with_error("out of Mach ports");
}

void start_mach(void) {
    LOCK_PORTS();
    g_task_port = create_port(PK_TASK);
    g_host_port = create_port(PK_HOST);
    g_clock_ports[0] = create_port(PK_CLOCK);
    g_clock_ports[1] = create_port(PK_CLOCK);
    g_bootstrap_port = create_port(PK_BOOTSTRAP);
    g_iokit_port = create_port(PK_IOMASTER);
    g_voucher_port = create_port(PK_VOUCHER);
    UNLOCK_PORTS();
}

uint32_t mach_iokit_port(void) {
    LOCK_PORTS();
    get_port(g_iokit_port)->send_rights++;
    UNLOCK_PORTS();
    return g_iokit_port;
}

uint32_t mach_task_self_name(void) {
    return g_task_port;
}

uint32_t mach_new_thread_port(void) {
    LOCK_PORTS();
    uint32_t count = create_port(PK_THREAD);
    UNLOCK_PORTS();
    return count;
}

static void remove_from_port_set(uint32_t set_name, uint32_t name) {
    MachPort *port = get_port(set_name), *port_set = get_port(name);
    if (port) {
        for (int i = 0; i < port->member_count; i++) {
            if (port->members[i] == name) {
                port->members[i] = port->members[--port->member_count];
                break;
            }
        }
    }
    if (port_set) {
        for (int i = 0; i < port_set->port_set_count; i++) {
            if (port_set->port_sets[i] == set_name) {
                port_set->port_sets[i] = port_set->port_sets[--port_set->port_set_count];
                break;
            }
        }
    }
}

static uint32_t add_to_port_set(uint32_t set_name, uint32_t name) {
    MachPort *port = get_port(set_name), *port_set = get_port(name);
    if (!port || !port_set || port->kind != PK_SET) {
        return KERN_INVALID_NAME;
    }
    for (int i = 0; i < port_set->port_set_count; i++) {
        if (port_set->port_sets[i] == set_name) {
            return 0;
        }
    }
    if (port_set->port_set_count == 64) {
        LOG_WARNING("mach port in too many sets");
        return KERN_FAILURE;
    }
    port_set->port_sets[port_set->port_set_count++] = set_name;
    port->members = realloc(port->members, (port->member_count + 1) * 4);
    port->members[port->member_count++] = name;
    if (port_set->head) {
        WakeAllConditionVariable(&port->wake);
        kqueue_port_ready(name, &set_name, 1);
    }
    return 0;
}

static void free_queued_messages(MachPort *port) {
    for (QueuedMessage *queued = port->head; queued;) {
        QueuedMessage *next_queued = queued->next;
        free(queued);
        queued = next_queued;
    }
    port->head = port->tail = NULL;
}

static void free_port(uint32_t name) {
    MachPort *port = get_port(name);
    if (!port) {
        return;
    }
    while (port->port_set_count) {
        remove_from_port_set(port->port_sets[0], name);
    }
    while (port->member_count) {
        remove_from_port_set(name, port->members[0]);
    }
    free_queued_messages(port);
    free(port->members);
    port->members = NULL;
    port->kind = PK_FREE;
    WakeAllConditionVariable(&port->wake);
}

static void free_port_if_unused(uint32_t name) {
    MachPort *port = get_port(name);
    if (port && (port->kind == PK_QUEUE || port->kind == PK_SET || port->kind == PK_SEMA || port->kind == PK_DEAD) &&
        port->has_receive <= 0 && port->send_rights <= 0 && port->send_once_rights <= 0) {
        free_port(name);
    }
}

void mach_add_send(uint32_t name) {
    LOCK_PORTS();
    MachPort *port = get_port(name);
    if (port) {
        port->send_rights++;
    }
    UNLOCK_PORTS();
}

uint32_t mach_new_memory_entry(uint64_t addr, uint64_t size) {
    if (!addr) {
        int err;
        addr = vm_map(0, size, 3, 0, 0, 0, &err);
        if (!addr) {
            return 0;
        }
    }
    vm_pin(addr, size);
    LOCK_PORTS();
    uint32_t count = create_port(PK_MEMORY);
    get_port(count)->memory = addr;
    get_port(count)->memory_size = size;
    UNLOCK_PORTS();
    return count;
}

uint32_t mach_new_queue_port(void) {
    LOCK_PORTS();
    uint32_t count = create_port(PK_QUEUE);
    get_port(count)->has_receive = 1;
    get_port(count)->send_rights = 1000;
    UNLOCK_PORTS();
    return count;
}

uint32_t mach_new_winserver_port(void) {
    LOCK_PORTS();
    uint32_t count = create_port(PK_WINSERVER);
    get_port(count)->send_rights = 1000;
    UNLOCK_PORTS();
    return count;
}

typedef struct {
    uint32_t bits, size, remote, local, voucher;
    int32_t id;
} MessageHeader;

#define COMPLEX_MESSAGE 0x80000000u
#define MSG_SEND 1ull
#define MSG_RCV 2ull
#define MSG_RCV_LARGE 4ull
#define MSG_RCV_LARGE_IDENTITY 8ull
#define MSG_RCV_TIMEOUT 0x100ull
#define MSG64_VECTOR 0x100000000ull

int received_type(int disp) {
    switch (disp) {
        case 17:
        case 19:
        case 20:
            return 17;
        case 18:
        case 21:
            return 18;
        case 16:
            return 16;
    }
    return 0;
}

void add_port_right(uint32_t name, int disp) {
    MachPort *port = get_port(name);
    if (!port) {
        return;
    }
    if (disp == 19 || disp == 20) {
        port->send_rights++;
    } else if (disp == 21) {
        port->send_once_rights++;
    }
}

static const int g_trailer_sizes[8] = {8, 12, 20, 52, 60, 68, 68, 68};

static int trailer_size(uint64_t options) {
    return g_trailer_sizes[(options >> 24) & 7];
}

static void write_trailer(uint8_t *bytes, uint64_t options, uint32_t seqno, uint64_t context) {
    int count = trailer_size(options);
    memset(bytes, 0, count);
    uint32_t *words = (uint32_t *)bytes;
    words[1] = count;
    if (count >= 12) {
        words[2] = seqno;
    }
    if (count >= 20) {
        words[3] = 501;
        words[4] = 20;
    }
    if (count >= 52) {
        words[5] = 501;
        words[6] = 501;
        words[7] = 20;
        words[8] = 501;
        words[9] = 20;
        words[10] = (uint32_t)g_process_id;
        words[11] = 100;
        words[12] = 1;
    }
    if (count >= 60) {
        memcpy(bytes + 52, &context, 8);
    }
}

#define write_launchd_trailer(t, opts) ((void)0)

static void queue_message(uint32_t name, QueuedMessage *queued) {
    MachPort *port = get_port(name);
    if (!port) {
        free(queued);
        return;
    }
    queued->next = NULL;
    if (port->tail) {
        port->tail->next = queued;
    } else {
        port->head = queued;
    }
    port->tail = queued;
    WakeConditionVariable(&port->wake);
    for (int i = 0; i < port->port_set_count; i++) {
        MachPort *port_set = get_port(port->port_sets[i]);
        if (port_set) {
            WakeConditionVariable(&port_set->wake);
        }
    }
    kqueue_port_ready(name, port->port_sets, port->port_set_count);
}

int mach_port_has_msgs(uint32_t name) {
    LOCK_PORTS();
    MachPort *port = get_port(name);
    int result = 0;
    if (port) {
        result = port->head != NULL;
        for (int i = 0; !result && i < port->member_count; i++) {
            MachPort *port_set = get_port(port->members[i]);
            if (port_set && port_set->head) {
                result = 1;
            }
        }
    }
    UNLOCK_PORTS();
    return result;
}

static void copy_descriptors_in(uint8_t *cursor, uint32_t count) {
    for (uint32_t i = 0; i < count; i++) {
        uint8_t type = cursor[11];
        if (type == 0) {
            int disp = cursor[10];
            add_port_right(*(uint32_t *)cursor, disp);
            cursor[10] = (uint8_t)received_type(disp);
            cursor += 12;
            continue;
        }
        uint64_t addr = *(uint64_t *)cursor;
        uint32_t size = *(uint32_t *)(cursor + 12);
        uint64_t bytes = type == 2 ? (uint64_t)size * 4 : size;
        if (bytes) {
            int err;
            uint64_t copied = vm_map(0, bytes, 3, 0, 0, 0, &err);
            if (copied) {
                vm_touch(copied, bytes, 1);
                memcpy((void *)copied, (void *)addr, bytes);
            }
            if (cursor[8]) {
                vm_unmap(addr, bytes);
            }
            *(uint64_t *)cursor = copied;
            if (type == 2) {
                int disp = cursor[10];
                for (uint32_t k = 0; copied && k < size; k++) {
                    add_port_right(((uint32_t *)copied)[k], disp);
                }
                cursor[10] = (uint8_t)received_type(disp);
            }
        }
        cursor += 16;
    }
}

uint32_t mach_receive(uint32_t name, uint8_t *buffer, uint64_t rcv_size, uint64_t options, uint32_t timeout) {
    LOCK_PORTS();
    uint64_t end = mach_time_now() + timeout * 1000000ull;
    for (;;) {
        MachPort *port = get_port(name);
        if (!port || port->has_receive <= 0) {
            UNLOCK_PORTS();
            return MACH_RCV_INVALID_NAME;
        }
        uint32_t source_port = 0;
        if (port->kind == PK_SET) {
            for (int i = 0; i < port->member_count; i++) {
                MachPort *port_set = get_port(port->members[i]);
                if (port_set && port_set->head) {
                    source_port = port->members[i];
                    break;
                }
            }
        } else if (port->head) {
            source_port = name;
        }
        if (source_port) {
            MachPort *port_set = get_port(source_port);
            QueuedMessage *queued = port_set->head;
            MessageHeader *header = (MessageHeader *)queued->data;
            int toobig = queued->size + trailer_size(options) > rcv_size;
            if (toobig && (options & MSG_RCV_LARGE)) {
                if (rcv_size >= sizeof(MessageHeader)) {
                    MessageHeader *header_out = (MessageHeader *)buffer;
                    header_out->bits = 0;
                    header_out->size = queued->size;
                    if (options & MSG_RCV_LARGE_IDENTITY) {
                        header_out->local = source_port;
                    }
                    header_out->id = header->id;
                }
                UNLOCK_PORTS();
                return MACH_RCV_TOO_LARGE;
            }
            port_set->head = queued->next;
            if (!port_set->head) {
                port_set->tail = NULL;
            }
            uint32_t sequence = port_set->sequence++;
            uint64_t context = port_set->context;
            int local_type = (header->bits >> 8) & 0x1F;
            if (local_type == 18) {
                port_set->send_once_rights--;
            } else if (local_type == 17 && port_set->send_rights > 0) {
                port_set->send_rights--;
            }
            if (port->kind == PK_SET) {
                for (int i = 0; i < port->member_count - 1; i++) {
                    if (port->members[i] == source_port) {
                        memmove(port->members + i, port->members + i + 1, (port->member_count - i - 1) * 4);
                        port->members[port->member_count - 1] = source_port;
                        break;
                    }
                }
            }
            UNLOCK_PORTS();
            if (toobig) {
                free(queued);
                return MACH_RCV_TOO_LARGE;
            }
            memcpy(buffer, queued->data, queued->size);
            write_trailer(buffer + queued->size, options, sequence, context);
            if (header->id == 0x20000000) {
                write_launchd_trailer(buf + m->size, opts);
            }
            LOG_TRACE("mach: received id %d size %u on port %#x", header->id, queued->size, source_port);
            free(queued);
            return 0;
        }
        if ((options & MSG_RCV_TIMEOUT) && mach_time_now() >= end) {
            UNLOCK_PORTS();
            return MACH_RCV_TIMED_OUT;
        }
        wait_until(&port->wake, &g_ports_lock, options & MSG_RCV_TIMEOUT ? end : 0);
    }
}

static uint32_t create_semaphore(int value) {
    LOCK_PORTS();
    uint32_t count = create_port(PK_SEMA);
    get_port(count)->count = value;
    UNLOCK_PORTS();
    return count;
}

static void answer_host_call(int id, const uint8_t *request_bytes, RpcReply *reply) {
    SYSTEM_INFO system_info;
    GetSystemInfo(&system_info);
    uint32_t count = system_info.dwNumberOfProcessors;
    MEMORYSTATUSEX memory_status = {sizeof memory_status};
    GlobalMemoryStatusEx(&memory_status);
    switch (id) {
        case 200: {
            if (REQUEST_U32(32) == 1) {
                uint32_t words[12] = {count, count, 0x80000000u, 7, 8, 1, count / 2, count / 2, count, count};
                memcpy(&words[10], &memory_status.ullTotalPhys, 8);
                reply_result(reply, 0);
                reply_words(reply, words, 12, REQUEST_U32(36));
            } else if (REQUEST_U32(32) == 5) {
                static const uint32_t words[8] = {79, 80, 64, 63, 4, 0, 0, 79};
                reply_result(reply, 0);
                reply_words(reply, words, 8, REQUEST_U32(36));
            } else {
                LOG_WARNING("host_info flavor %u", REQUEST_U32(32));
                reply_result(reply, KERN_INVALID_ARGUMENT);
            }
            return;
        }
        case 202:
            reply_result(reply, 0);
            reply_u64(reply, GUEST_PAGE);
            return;
        case 205:
            reply_port(reply, g_iokit_port);
            return;
        case 206:
            reply_port(reply, g_clock_ports[REQUEST_U32(32) ? 1 : 0]);
            return;
        case 412:
            reply_port(reply, g_host_port);
            return;
        case 216:
        case 219: {
            uint32_t words[64] = {0};
            uint64_t free_pages = memory_status.ullAvailPhys / GUEST_PAGE,
                     used_pages = memory_status.ullTotalPhys / GUEST_PAGE - free_pages;
            if (REQUEST_U32(32) == 2 || REQUEST_U32(32) == 4) {
                words[0] = (uint32_t)free_pages;
                words[1] = (uint32_t)(used_pages / 2);
                words[2] = words[3] = (uint32_t)(used_pages / 4);
            }
            reply_result(reply, 0);
            reply_words(reply, words, 64, REQUEST_U32(36));
            return;
        }
    }
    LOG_WARNING("host RPC %d unimplemented", id);
    reply_result(reply, UNKNOWN_CALL);
}

extern uint64_t g_dyld_image_infos;

static void answer_task_call(int id, const uint8_t *request_bytes, RpcReply *reply) {
    switch (id) {
        case 3405: {
            uint32_t words[128] = {0}, info_count = 128, flags = REQUEST_U32(32);
            uint64_t resident_size = 200u << 20, virtual_size = 4ull << 30, info_size = 0x170;
            if (flags == 17) {
                memcpy(words, &g_dyld_image_infos, 8);
                memcpy(words + 2, &info_size, 8);
                words[4] = 1;
                info_count = 5;
            } else if (flags == 20) {
                memcpy(words, &virtual_size, 8);
                memcpy(words + 2, &resident_size, 8);
                memcpy(words + 4, &resident_size, 8);
                info_count = 12;
            } else if (flags == 15) {
                words[0] = words[1] = words[3] = 501;
                words[2] = words[4] = 20;
                words[5] = (uint32_t)g_process_id;
                words[6] = 100;
                words[7] = 1;
                info_count = 8;
            } else if (flags == 13) {
                words[0] = 501;
                words[1] = 20;
                info_count = 2;
            } else if (flags == 5 || flags == 18) {
                memcpy(words + 1, &virtual_size, 8);
                memcpy(words + 3, &resident_size, 8);
                info_count = 10;
            } else if (flags == 22) {
                memcpy(words, &virtual_size, 8);
                words[3] = (uint32_t)GUEST_PAGE;
                memcpy(words + 4, &resident_size, 8);
                memcpy(words + 6, &resident_size, 8);
            } else {
                LOG_INFO("task_info flavor %u returns zeros", flags);
            }
            reply_result(reply, 0);
            reply_words(reply, words, info_count, REQUEST_U32(36));
            return;
        }
        case 3409:
            reply_port(reply, REQUEST_U32(32) == 4   ? g_bootstrap_port
                              : REQUEST_U32(32) == 1 ? g_task_port
                              : REQUEST_U32(32) == 2 ? g_host_port
                                                     : 0);
            return;
        case 8000:
            set_restart_ranges(request_bytes + 36, (int)REQUEST_U32(32));
            reply_result(reply, 0);
            return;
        case 8001:
            sync_restart_ranges();
            reply_result(reply, 0);
            return;
        case 3403:
        case 3406:
        case 3410:
        case 3413:
        case 3419:
        case 3420:
            reply_result(reply, 0);
            return;
        case 3404:
            reply_result(reply, KERN_FAILURE);
            return;
        case 3418:
            reply_port(reply, create_semaphore((int)REQUEST_U32(36)));
            return;
        case 3204: {
            LOCK_PORTS();
            uint32_t k = create_port(REQUEST_U32(32) == 3 ? PK_SET : PK_QUEUE);
            get_port(k)->has_receive = 1;
            get_port(k)->send_rights = 0;
            UNLOCK_PORTS();
            reply_result(reply, 0);
            reply_u32(reply, k);
            return;
        }
        case 3217: {
            uint32_t words[32] = {REQUEST_U32(36) == 1 ? 5 : 0};
            reply_result(reply, 0);
            reply_words(reply, words, 32, REQUEST_U32(40));
            return;
        }
        case 3207: {
            LOCK_PORTS();
            MachPort *port = get_port(REQUEST_U32(32));
            int value = !port                  ? 0
                        : REQUEST_U32(36) == 0 ? port->send_rights
                        : REQUEST_U32(36) == 1 ? port->has_receive
                        : REQUEST_U32(36) == 2 ? port->send_once_rights
                        : port->kind == PK_SET ? port->has_receive
                                               : 0;
            UNLOCK_PORTS();
            reply_result(reply, port ? 0 : KERN_INVALID_NAME);
            if (port) {
                reply_u32(reply, (uint32_t)value);
            }
            return;
        }
        case 3228: {
            LOCK_PORTS();
            MachPort *port = get_port(REQUEST_U32(32));
            uint64_t info_count = port ? port->context : 0;
            UNLOCK_PORTS();
            reply_result(reply, port ? 0 : KERN_INVALID_NAME);
            if (port) {
                reply_u64(reply, info_count);
            }
            return;
        }
        case 3229: {
            LOCK_PORTS();
            MachPort *port = get_port(REQUEST_U32(32));
            if (port) {
                port->context = REQUEST_U64(36);
            }
            UNLOCK_PORTS();
            reply_result(reply, 0);
            return;
        }
        case 3215: {
            uint32_t name = REQUEST_U32(32);
            int depth = (int)REQUEST_U32(36);
            LOCK_PORTS();
            MachPort *port = get_port(name);
            if (port) {
                add_port_right(name, depth);
            }
            UNLOCK_PORTS();
            if (!port) {
                reply_result(reply, KERN_INVALID_NAME);
                return;
            }
            reply->size = 0;
            reply->is_complex = 1;
            reply_u32(reply, 1);
            reply_u32(reply, name);
            reply_u32(reply, 0);
            reply_u32(reply, (uint32_t)received_type(depth) << 16);
            return;
        }
        case 3210:
        case 3213:
        case 3216:
        case 3218:
            reply_result(reply, 0);
            return;
        case 4802:
        case 3802:
            if (!REQUEST_U32(48)) {
                vm_protect(REQUEST_U64(32), REQUEST_U64(40), (int)REQUEST_U32(52));
            }
            reply_result(reply, 0);
            return;
        case 4803:
        case 4809:
        case 4810:
        case 3803:
            reply_result(reply, 0);
            return;
        case 4807:
            memmove((void *)REQUEST_U64(48), (void *)REQUEST_U64(32), REQUEST_U64(40));
            reply_result(reply, 0);
            return;
        case 4808: {
            SIZE_T bytes_copied = 0;
            vm_touch(REQUEST_U64(32), REQUEST_U64(40), 0);
            vm_touch(REQUEST_U64(48), REQUEST_U64(40), 1);
            if (!ReadProcessMemory(GetCurrentProcess(), (void *)REQUEST_U64(32), (void *)REQUEST_U64(48),
                                   REQUEST_U64(40), &bytes_copied)) {
                reply_result(reply, KERN_INVALID_ADDRESS);
                return;
            }
            reply_result(reply, 0);
            reply_u64(reply, bytes_copied);
            return;
        }
        case 4815:
        case 4816: {
            uint64_t address = REQUEST_U64(32), size;
            int protection_value;
            uint32_t words[19] = {0};
            if (!vm_region(&address, &size, &protection_value)) {
                reply_result(reply, KERN_INVALID_ADDRESS);
                return;
            }
            words[0] = (uint32_t)protection_value;
            words[1] = 7;
            if (id == 4816) {
                reply_port(reply, 0);
                reply_ndr(reply);
                reply_u64(reply, address);
                reply_u64(reply, size);
                reply_words(reply, words, 9, REQUEST_U32(44));
            } else {
                reply_result(reply, 0);
                reply_u64(reply, address);
                reply_u64(reply, size);
                reply_u32(reply, 0);
                reply_words(reply, words, 19, REQUEST_U32(44));
            }
            return;
        }
        case 4811: {
            uint32_t object = REQUEST_U32(28), flags = REQUEST_U32(72);
            uint64_t size = REQUEST_U64(56), offset = REQUEST_U64(76);
            int err = 0;
            LOCK_PORTS();
            MachPort *port = get_port(object);
            int k = port ? port->kind : 0;
            uint64_t mapped = port ? port->memory : 0, milliseconds = port ? port->memory_size : 0;
            UNLOCK_PORTS();
            if (k == PK_MEMORY) {
                if (offset + size > ((milliseconds + GUEST_PAGE - 1) & ~(GUEST_PAGE - 1))) {
                    LOG_WARNING("mapping %#llx bytes at %#llx of a %#llx byte object", TO_ULL(size), TO_ULL(offset),
                                TO_ULL(milliseconds));
                }
                uint64_t depth = mapped + offset;
                if (!(flags & 1) || REQUEST_U32(84)) {
                    depth =
                        vm_map(REQUEST_U64(48), size, 3, !(flags & 1), !!(flags & 0x4000), REQUEST_U64(64) + 1, &err);
                    if (!depth) {
                        reply_result(reply, KERN_NO_SPACE);
                        return;
                    }
                    vm_touch(depth, size, 1);
                    vm_touch(mapped + offset, size, 0);
                    memcpy((void *)depth, (void *)(mapped + offset), size);
                    if (!REQUEST_U32(84)) {
                        LOG_WARNING("fixed mapping of a shared object is a private copy");
                    }
                }
                reply_result(reply, 0);
                reply_u64(reply, depth);
                return;
            }
            if (object) {
                LOG_WARNING("mach_vm_map of port %#x (%s)", object, g_port_kinds[k]);
            }
            uint64_t depth = vm_map(REQUEST_U64(48), size, (int)REQUEST_U32(88), !(flags & 1), !!(flags & 0x4000),
                                    REQUEST_U64(64) + 1, &err);
            reply_result(reply, depth ? 0 : KERN_NO_SPACE);
            if (depth) {
                reply_u64(reply, depth);
            }
            return;
        }
        case 4817:
        case 3825: {
            uint64_t size = REQUEST_U64(48), offset = REQUEST_U64(56);
            uint32_t perm = REQUEST_U32(64), parent = REQUEST_U32(28);
            LOCK_PORTS();
            MachPort *port = get_port(parent);
            if (port && port->kind == PK_MEMORY) {
                offset += port->memory;
            }
            UNLOCK_PORTS();
            uint32_t count = mach_new_memory_entry((perm & 0x20000) ? 0 : offset & ~(GUEST_PAGE - 1), size);
            reply_port(reply, count);
            reply_ndr(reply);
            reply_u64(reply, (size + GUEST_PAGE - 1) & ~(GUEST_PAGE - 1));
            return;
        }
        case 4813: {
            uint64_t size = REQUEST_U64(56), source_address = REQUEST_U64(76), address = source_address, region_size;
            uint32_t flags = REQUEST_U32(72);
            int err = 0, protection_value = 5;
            uint64_t depth =
                vm_map(REQUEST_U64(48), size, 3, !(flags & 1), !!(flags & 0x4000), REQUEST_U64(64) + 1, &err);
            if (!depth) {
                reply_result(reply, KERN_NO_SPACE);
                return;
            }
            vm_touch(source_address, size, 0);
            vm_touch(depth, size, 1);
            memcpy((void *)depth, (void *)source_address, size);
            vm_region(&address, &region_size, &protection_value);
            if (protection_value & 4) {
                protection_value = 5;
            }
            vm_protect(depth, size, protection_value);
            reply_result(reply, 0);
            reply_u64(reply, depth);
            reply_u32(reply, (uint32_t)protection_value);
            reply_u32(reply, 7);
            return;
        }
    }
    LOG_WARNING("task RPC %d unimplemented", id);
    reply_result(reply, UNKNOWN_CALL);
}

static void answer_thread_call(uint32_t self, int id, const uint8_t *request_bytes, RpcReply *reply) {
    uint32_t words[32] = {0};
    switch (id) {
        case 3605:
            reply_result(reply, (uint32_t)suspend_thread_port(self));
            return;
        case 3606:
            reply_result(reply, (uint32_t)resume_thread_port(self));
            return;
        case 3607:
        case 3608:
            reply_result(reply, 0);
            return;
        case 3603: {
            uint64_t thread_state[21];
            int error = get_thread_state(self, thread_state);
            uint32_t flags = REQUEST_U32(32);
            if (error || (flags != 4 && flags != 7)) {
                reply_result(reply, error ? (uint32_t)error : KERN_INVALID_ARGUMENT);
                return;
            }
            reply_result(reply, 0);
            if (flags == 7) {
                uint32_t w[44] = {4, 42};
                memcpy(w + 2, thread_state, 168);
                reply_words(reply, w, 44, REQUEST_U32(36));
            } else {
                reply_words(reply, (uint32_t *)thread_state, 42, REQUEST_U32(36));
            }
            return;
        }
        case 3611:
        case 3613:
        case 3616:
        case 3617:
            reply_result(reply, 0);
            return;
        case 3612:
            words[6] = 1;
            reply_result(reply, 0);
            reply_words(reply, words, 32, REQUEST_U32(36));
            return;
        case 3618:
            reply_result(reply, 0);
            reply_words(reply, words, 16, REQUEST_U32(36));
            reply_u32(reply, 0);
            return;
    }
    LOG_WARNING("thread RPC %d unimplemented", id);
    reply_result(reply, UNKNOWN_CALL);
}

static void answer_clock_call(uint32_t name, int id, RpcReply *reply) {
    if (id != 1000) {
        LOG_WARNING("clock RPC %d unimplemented", id);
        reply_result(reply, UNKNOWN_CALL);
        return;
    }
    uint64_t nanoseconds = mach_time_now();
    if (name == g_clock_ports[1]) {
        FILETIME file_time;
        GetSystemTimePreciseAsFileTime(&file_time);
        nanoseconds =
            ((((uint64_t)file_time.dwHighDateTime << 32) | file_time.dwLowDateTime) - 116444736000000000ull) * 100;
    }
    reply_result(reply, 0);
    reply_u32(reply, (uint32_t)(nanoseconds / 1000000000));
    reply_u32(reply, (uint32_t)(nanoseconds % 1000000000));
}

static QueuedMessage *answer_kernel_call(uint32_t dest, int kind, int id, const uint8_t *request, uint32_t size,
                                         uint32_t reply_port, uint64_t rbp) {
    QueuedMessage *queued = malloc(sizeof *queued + 65536);
    RpcReply reply = {queued->data + sizeof(MessageHeader), 0, 0};
    switch (kind) {
        case PK_HOST:
            answer_host_call(id, request, &reply);
            break;
        case PK_TASK:
            answer_task_call(id, request, &reply);
            break;
        case PK_THREAD:
            answer_thread_call(dest, id, request, &reply);
            break;
        case PK_CLOCK:
            answer_clock_call(dest, id, &reply);
            break;
        case PK_WINSERVER:
            answer_window_server_call(dest, id, request, size, &reply, rbp);
            break;
        case PK_IOMASTER:
            LOG_TRACE("iokit: request %d", id);
            reply_result(&reply, 0xE00002F0u);
            break;
        case PK_BOOTSTRAP: {
            static const char clock_key[8] = "error\0\0";
            reply_u32(&reply, 0x40585043);
            reply_u32(&reply, 5);
            reply_u32(&reply, 0xF000);
            reply_u32(&reply, 24);
            reply_u32(&reply, 1);
            memcpy(reply.bytes + reply.size, clock_key, 8);
            reply.size += 8;
            reply_u32(&reply, 0x3000);
            reply_u64(&reply, 3);
            {
                static volatile LONG burst;
                static ULONGLONG since;
                ULONGLONG now = GetTickCount64();
                if (now - since > 1000) {
                    since = now;
                    burst = 0;
                }
                if (InterlockedIncrement(&burst) > 40 && current_thread()->kind == 2) {
                    Sleep(500);
                }
            }
            LOG_TRACE("launchd: request %#x refused", id);
            break;
        }
        default:
            LOG_WARNING("RPC %d to %s port %#x unimplemented", id, g_port_kinds[kind], dest);
            reply_result(&reply, UNKNOWN_CALL);
    }
    queued->size = (uint32_t)((sizeof(MessageHeader) + reply.size + 3) & ~3u);
    *(MessageHeader *)queued->data =
        (MessageHeader){(18u << 8) | (reply.is_complex ? COMPLEX_MESSAGE : 0), queued->size, 0, reply_port, 0,
                        kind == PK_BOOTSTRAP ? 0x20000000 : id + 100};
    LOG_TRACE("mach: kernel RPC %s %d -> reply %u bytes%s", g_port_kinds[kind], id, queued->size,
              reply.is_complex ? " (complex)" : "");
    return queued;
}

typedef struct {
    uint8_t *data;
    uint64_t opts;
    uint32_t bits, send_size, remote, local, rcv_name, rcv_size, timeout;
    int32_t id;
} MessageArgs;

static uint64_t handle_mach_message(MessageArgs x, CONTEXT *registers) {
    uint8_t *sbuf = x.data, *rbuf = x.data;
    if (x.opts & MSG64_VECTOR) {
        uint64_t *vector = (uint64_t *)x.data;
        uint32_t *words = (uint32_t *)x.data;
        sbuf = (uint8_t *)vector[0];
        rbuf = vector[1] ? (uint8_t *)vector[1] : sbuf;
        x.send_size = words[4];
        x.rcv_size = words[5];
    }
    if (x.opts & MSG_SEND) {
        LOCK_PORTS();
        MachPort *port = get_port(x.remote);
        int kind = port ? port->kind : PK_FREE, recv = port ? port->has_receive : 0;
        UNLOCK_PORTS();
        if (kind == PK_FREE) {
            char text[256];
            LOG_WARNING("mach_msg to invalid port %#x id %d from %s", x.remote, x.id,
                        describe_address(*(uint64_t *)registers->Rsp, text, sizeof text));
            return MACH_SEND_INVALID_DEST;
        }
        if (kind == PK_DEAD || (kind == PK_QUEUE && recv <= 0)) {
            return MACH_SEND_INVALID_DEST;
        }
        if (kind == PK_QUEUE || kind == PK_TIMER) {
            QueuedMessage *queued = malloc(sizeof *queued + x.send_size + 8);
            queued->size = (x.send_size + 3) & ~3u;
            memcpy(queued->data, sbuf, x.send_size);
            int remote_type = x.bits & 0x1F, local_type = (x.bits >> 8) & 0x1F;
            LOCK_PORTS();
            if (x.bits & COMPLEX_MESSAGE) {
                copy_descriptors_in(queued->data + 28, *(uint32_t *)(queued->data + 24));
            }
            add_port_right(x.remote, remote_type);
            if (x.local) {
                add_port_right(x.local, local_type);
            }
            *(MessageHeader *)queued->data =
                (MessageHeader){(uint32_t)received_type(local_type) | ((uint32_t)received_type(remote_type) << 8) |
                                    (x.bits & COMPLEX_MESSAGE),
                                queued->size,
                                x.local,
                                x.remote,
                                0,
                                x.id};
            queue_message(x.remote, queued);
            UNLOCK_PORTS();
        } else {
            QueuedMessage *queued =
                answer_kernel_call(x.remote, kind, x.id, sbuf, x.send_size, x.local, registers->Rbp);
            if ((x.opts & MSG_RCV) && x.local && x.rcv_name == x.local &&
                queued->size + trailer_size(x.opts) <= x.rcv_size) {
                memcpy(rbuf, queued->data, queued->size);
                write_trailer(rbuf + queued->size, x.opts, 0, 0);
                if (kind == PK_BOOTSTRAP) {
                    write_launchd_trailer(rbuf + m->size, x.opts);
                }
                free(queued);
                return 0;
            }
            LOCK_PORTS();
            if (x.local && get_port(x.local)) {
                get_port(x.local)->send_once_rights++;
                queue_message(x.local, queued);
            } else {
                free(queued);
            }
            UNLOCK_PORTS();
        }
    }
    if (x.opts & MSG_RCV) {
        return mach_receive(x.rcv_name, rbuf, x.rcv_size, x.opts, x.timeout);
    }
    return 0;
}

static uint32_t wait_semaphore(uint32_t name, int timed, uint64_t nanoseconds) {
    LOCK_PORTS();
    MachPort *port = get_port(name);
    if (!port || port->kind != PK_SEMA) {
        UNLOCK_PORTS();
        return KERN_INVALID_ARGUMENT;
    }
    uint64_t end = nanoseconds > 1000000000000000000ull ? ~0ull : mach_time_now() + nanoseconds;
    while (port->count <= 0) {
        if (timed && mach_time_now() >= end) {
            UNLOCK_PORTS();
            return KERN_OPERATION_TIMED_OUT;
        }
        wait_until(&port->wake, &g_ports_lock, timed ? end : 0);
        if (port->kind != PK_SEMA) {
            UNLOCK_PORTS();
            return 37;
        }
    }
    port->count--;
    UNLOCK_PORTS();
    return 0;
}

static uint32_t signal_semaphore(uint32_t name) {
    LOCK_PORTS();
    MachPort *port = get_port(name);
    int ok = port && port->kind == PK_SEMA;
    if (ok) {
        port->count++;
        WakeConditionVariable(&port->wake);
    }
    UNLOCK_PORTS();
    return ok ? 0 : KERN_INVALID_ARGUMENT;
}

void signal_semaphore_port(uint32_t name) {
    signal_semaphore(name);
}

static uint64_t timespec_to_ns(uint64_t seconds, uint64_t nanoseconds) {
    return (seconds & 0xFFFFFFFF) * 1000000000ull + (nanoseconds & 0xFFFFFFFF);
}

static SRWLOCK g_timer_lock = SRWLOCK_INIT;
static CONDITION_VARIABLE g_timer_wake = CONDITION_VARIABLE_INIT;

static struct {
    uint32_t name;
    uint64_t at;
} g_timers[512];

static int g_timer_count;

static void fire_timer(uint32_t name) {
    QueuedMessage *queued = calloc(1, sizeof *queued + 64);
    queued->size = 48;
    *(MessageHeader *)queued->data = (MessageHeader){18u << 8, 48, 0, name, 0, 0};
    LOCK_PORTS();
    MachPort *port = get_port(name);
    if (port && port->kind == PK_TIMER && !port->head) {
        port->send_once_rights++;
        queue_message(name, queued);
    } else {
        free(queued);
    }
    UNLOCK_PORTS();
}

static DWORD WINAPI timer_thread(LPVOID context) {
    (void)context;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    AcquireSRWLockExclusive(&g_timer_lock);
    for (;;) {
        uint64_t now = mach_time_now(), next = 0;
        uint32_t due_timer = 0;
        for (int i = 0; i < g_timer_count; i++) {
            if (g_timers[i].at <= now) {
                due_timer = g_timers[i].name;
                g_timers[i] = g_timers[--g_timer_count];
                break;
            }
            if (!next || g_timers[i].at < next) {
                next = g_timers[i].at;
            }
        }
        if (due_timer) {
            ReleaseSRWLockExclusive(&g_timer_lock);
            fire_timer(due_timer);
            AcquireSRWLockExclusive(&g_timer_lock);
        } else {
            wait_until(&g_timer_wake, &g_timer_lock, next);
        }
    }
    return 0;
}

static void stop_timer(uint32_t name) {
    AcquireSRWLockExclusive(&g_timer_lock);
    for (int i = 0; i < g_timer_count; i++) {
        if (g_timers[i].name == name) {
            g_timers[i] = g_timers[--g_timer_count];
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_timer_lock);
}

static uint64_t start_timer(uint32_t name, uint64_t deadline) {
    static volatile LONG is_running;
    LOCK_PORTS();
    MachPort *port = get_port(name);
    int ok = port && port->kind == PK_TIMER;
    UNLOCK_PORTS();
    if (!ok) {
        return KERN_INVALID_ARGUMENT;
    }
    if (!InterlockedExchange(&is_running, 1)) {
        CloseHandle(CreateThread(NULL, 0x40000, timer_thread, NULL, 0, NULL));
    }
    stop_timer(name);
    AcquireSRWLockExclusive(&g_timer_lock);
    if (g_timer_count < 512) {
        g_timers[g_timer_count].name = name;
        g_timers[g_timer_count++].at = deadline ? deadline : 1;
    } else {
        LOG_WARNING("mk_timer: too many");
    }
    ReleaseSRWLockExclusive(&g_timer_lock);
    WakeConditionVariable(&g_timer_wake);
    return 0;
}

static uint32_t change_port_refs(uint32_t name, int right, int delta) {
    LOCK_PORTS();
    MachPort *port = get_port(name);
    if (!port) {
        UNLOCK_PORTS();
        return KERN_INVALID_NAME;
    }
    if (right == 1 || right == 3) {
        port->has_receive += delta;
        if (port->has_receive <= 0) {
            if (port->kind == PK_SET || port->send_rights <= 0) {
                free_port(name);
            } else {
                free_queued_messages(port);
                while (port->port_set_count) {
                    remove_from_port_set(port->port_sets[0], name);
                }
                port->kind = PK_DEAD;
                WakeAllConditionVariable(&port->wake);
            }
        }
    } else {
        if (right == 0) {
            port->send_rights += delta;
        } else if (right == 2) {
            port->send_once_rights += delta;
        }
        free_port_if_unused(name);
    }
    UNLOCK_PORTS();
    return 0;
}

static uint32_t create_receive_port(int kind, int send, uint64_t context) {
    LOCK_PORTS();
    uint32_t k = create_port(kind);
    MachPort *port = get_port(k);
    port->has_receive = 1;
    port->send_rights = send;
    port->context = context;
    UNLOCK_PORTS();
    return k;
}

static uint8_t g_warned[256];

uint64_t handle_mach_trap(int number, SyscallArgs *args) {
    uint64_t *address_inout = args->a;
    int err = 0;
    uint32_t first_name = (uint32_t)address_inout[0], second_name = (uint32_t)address_inout[1],
             third_name = (uint32_t)address_inout[2];
    LOG_TRACE("mach %d (%#llx, %#llx, %#llx, %#llx, %#llx, %#llx)", number, TO_ULL(address_inout[0]),
              TO_ULL(address_inout[1]), TO_ULL(address_inout[2]), TO_ULL(address_inout[3]), TO_ULL(address_inout[4]),
              TO_ULL(address_inout[5]));
    switch (number) {
        case 10:
        case 15: {
            uint32_t flags = (uint32_t)(number == 10 ? address_inout[3] : address_inout[4]);
            uint64_t value =
                vm_map(*(uint64_t *)address_inout[1], address_inout[2], number == 10 ? 3 : (int)address_inout[5],
                       !(flags & 1), !!(flags & 0x4000), number == 10 ? 0 : address_inout[3] + 1, &err);
            if (!value) {
                return KERN_NO_SPACE;
            }
            *(uint64_t *)address_inout[1] = value;
            LOG_TRACE("  -> %#llx", TO_ULL(value));
            return 0;
        }
        case 11:
            if (address_inout[3]) {
                *(int *)address_inout[3] = 0;
            }
            return 0;
        case 12:
            vm_unmap(address_inout[1], address_inout[2]);
            return 0;
        case 13:
            if (address_inout[1]) {
                *(uint32_t *)address_inout[1] = 0;
            }
            return 0;
        case 14:
            if (!address_inout[3]) {
                vm_protect(address_inout[1], address_inout[2], (int)address_inout[4]);
            }
            return 0;
        case 16:
            *(uint32_t *)address_inout[2] = create_receive_port(address_inout[1] == 3   ? PK_SET
                                                                : address_inout[1] == 4 ? PK_DEAD
                                                                                        : PK_QUEUE,
                                                                0, 0);
            return 0;
        case 18: {
            LOCK_PORTS();
            MachPort *port = get_port(second_name);
            if (port) {
                if (port->send_rights > 0) {
                    port->send_rights--;
                } else if (port->send_once_rights > 0) {
                    port->send_once_rights--;
                }
                free_port_if_unused(second_name);
            }
            UNLOCK_PORTS();
            return port ? 0 : KERN_INVALID_NAME;
        }
        case 19:
            return change_port_refs(second_name, (int)address_inout[2], (int)address_inout[3]);
        case 20: {
            LOCK_PORTS();
            MachPort *port = get_port(second_name);
            uint32_t value = KERN_INVALID_NAME;
            if (port) {
                while (port->port_set_count) {
                    remove_from_port_set(port->port_sets[0], second_name);
                }
                value = third_name ? add_to_port_set(third_name, second_name) : 0;
            }
            UNLOCK_PORTS();
            return value;
        }
        case 21: {
            LOCK_PORTS();
            MachPort *port = get_port(second_name);
            add_port_right(second_name, (int)address_inout[3]);
            UNLOCK_PORTS();
            return port ? 0 : KERN_INVALID_NAME;
        }
        case 22: {
            LOCK_PORTS();
            uint32_t value = add_to_port_set(third_name, second_name);
            UNLOCK_PORTS();
            return value;
        }
        case 23:
            LOCK_PORTS();
            remove_from_port_set(third_name, second_name);
            UNLOCK_PORTS();
            return 0;
        case 24: {
            uint32_t flags = *(uint32_t *)address_inout[1];
            *(uint32_t *)address_inout[3] = create_receive_port(PK_QUEUE, (flags & 0x10) ? 1 : 0, address_inout[2]);
            return 0;
        }
        case 25: {
            LOCK_PORTS();
            MachPort *port = get_port(second_name);
            if (port) {
                port->send_rights += (int)address_inout[2];
                port->has_receive = 1;
            }
            UNLOCK_PORTS();
            return port ? change_port_refs(second_name, 1, -1) : KERN_INVALID_NAME;
        }
        case 26:
        case 50:
            return create_receive_port(PK_QUEUE, 0, 0);
        case 27:
            return current_thread()->port;
        case 28:
            return g_task_port;
        case 29:
            return g_host_port;
        case 31:
        case 32: {
            MessageHeader header = {0};
            if (address_inout[1] & MSG_SEND) {
                header = *(MessageHeader *)address_inout[0];
            }
            return handle_mach_message((MessageArgs){(uint8_t *)address_inout[0], address_inout[1] & 0xFFFFFFFF,
                                                     header.bits, third_name, header.remote, header.local,
                                                     (uint32_t)address_inout[4], (uint32_t)address_inout[3],
                                                     (uint32_t)address_inout[5], header.id},
                                       args->context);
        }
        case 47:

            return handle_mach_message((MessageArgs){(uint8_t *)address_inout[0], address_inout[1], third_name,
                                                     (uint32_t)(address_inout[2] >> 32), (uint32_t)address_inout[3],
                                                     (uint32_t)(address_inout[3] >> 32),
                                                     (uint32_t)(address_inout[5] >> 32), (uint32_t)address_inout[6],
                                                     (uint32_t)address_inout[7], (int32_t)(address_inout[4] >> 32)},
                                       args->context);
        case 33:
        case 35:
            return signal_semaphore(first_name);
        case 34: {
            LOCK_PORTS();
            MachPort *port = get_port(first_name);
            if (port) {
                port->count++;
                WakeAllConditionVariable(&port->wake);
            }
            UNLOCK_PORTS();
            return 0;
        }
        case 36:
            return wait_semaphore(first_name, 0, 0);
        case 37:
            signal_semaphore(second_name);
            return wait_semaphore(first_name, 0, 0);
        case 38:
            return wait_semaphore(first_name, 1, timespec_to_ns(address_inout[1], address_inout[2]));
        case 39:
            signal_semaphore(second_name);
            return wait_semaphore(first_name, 1, timespec_to_ns(address_inout[2], address_inout[3]));
        case 40: {
            uint32_t clock_port = address_inout[4] ? *(uint32_t *)address_inout[4] : 0;
            LOCK_PORTS();
            MachPort *port = get_port(second_name);
            if (port && address_inout[3]) {
                memset((void *)address_inout[3], 0, clock_port * 4);
                if (address_inout[2] == 1) {
                    *(uint32_t *)address_inout[3] = port->queue_limit;
                }
            }
            UNLOCK_PORTS();
            return port ? 0 : KERN_INVALID_NAME;
        }
        case 41: {
            LOCK_PORTS();
            MachPort *port = get_port(second_name);
            if (port) {
                port->context = address_inout[2];
            }
            UNLOCK_PORTS();
            return port ? 0 : KERN_INVALID_NAME;
        }
        case 42:
            return 0;
        case 43: {
            static LONG64 action = 1;
            uint64_t result = (uint64_t)InterlockedAdd64(&action, (LONG64)(address_inout[1] ? address_inout[1] : 1));
            if (address_inout[2]) {
                *(uint64_t *)address_inout[2] = result;
            }
            return 0;
        }
        case 44:
        case 45:
        case 48:
            if ((int)address_inout[1] != g_process_id) {
                return KERN_FAILURE;
            }
            *(uint32_t *)address_inout[2] = g_task_port;
            return 0;
        case 46:
            *(int *)address_inout[1] = g_process_id;
            return 0;
        case 59:
        case 60:
            SwitchToThread();
            return 0;
        case 61:
            if (address_inout[1] == 2 || address_inout[1] == 1) {
                sleep_until(mach_time_now() + third_name * 1000000ull);
            } else {
                SwitchToThread();
            }
            return 0;
        case 70:
            LOCK_PORTS();
            get_port(g_voucher_port)->send_rights++;
            UNLOCK_PORTS();
            *(uint32_t *)address_inout[3] = g_voucher_port;
            return 0;
        case 72:
            if (address_inout[3]) {
                *(uint32_t *)address_inout[3] = 0;
            }
            return 0;
        case 76: {
            LOCK_PORTS();
            MachPort *port = get_port(second_name);
            uint32_t timer_name = 0;
            if (port && port->kind == PK_DEAD) {
                timer_name = 0x100000;
            } else if (port) {
                timer_name = port->kind == PK_SET ? 0x80000 : port->has_receive > 0 ? 0x20000 : 0;
                if (port->send_rights > 0) {
                    timer_name |= 0x10000;
                }
                if (port->send_once_rights > 0 && !timer_name) {
                    timer_name = 0x40000;
                }
            }
            UNLOCK_PORTS();
            if (!port) {
                return KERN_INVALID_NAME;
            }
            *(uint32_t *)address_inout[2] = timer_name;
            return 0;
        }
        case 77:
            if (address_inout[6]) {
                *(uint32_t *)address_inout[6] = 0;
            }
            return 0;
        case 89:
            ((uint32_t *)address_inout[0])[0] = ((uint32_t *)address_inout[0])[1] = 1;
            return 0;
        case 90:
            sleep_until(address_inout[0]);
            return 0;
        case 91:
            return create_receive_port(PK_TIMER, 1, 0);
        case 92:
            stop_timer(first_name);
            LOCK_PORTS();
            free_port(first_name);
            UNLOCK_PORTS();
            return 0;
        case 93:
            return start_timer(first_name, address_inout[1]);
        case 94:
            stop_timer(first_name);
            if (address_inout[1]) {
                *(uint64_t *)address_inout[1] = 0;
            }
            return 0;
        case 95:
            return start_timer(first_name, address_inout[2]);
        case 96:
            *(uint32_t *)address_inout[1] = 0;
            return 0;
    }
    if (!g_warned[number & 255]) {
        char text[256];
        g_warned[number & 255] = 1;
        LOG_WARNING("Mach trap %d unimplemented from %s", number,
                    describe_address(*(uint64_t *)args->context->Rsp, text, sizeof text));
    }
    return KERN_NOT_SUPPORTED;
}

void mach_post(uint32_t name, int32_t id, const void *body, uint32_t count, uint32_t flags) {
    QueuedMessage *queued = calloc(1, sizeof *queued + sizeof(MessageHeader) + count + 8);
    queued->size = (uint32_t)(sizeof(MessageHeader) + count + 3) & ~3u;
    *(MessageHeader *)queued->data = (MessageHeader){(17u << 8) | flags, queued->size, 0, name, 0, id};
    memcpy(queued->data + sizeof(MessageHeader), body, count);
    LOCK_PORTS();
    queue_message(name, queued);
    UNLOCK_PORTS();
}
