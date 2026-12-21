#include "kernel.h"
#include "functions.h"
#include "mac_file.h"

#define TO_ULL(x) ((unsigned long long)(x))
#define EVFILT_READ (-1)
#define EVFILT_WRITE (-2)
#define EVFILT_TIMER (-7)
#define EVFILT_MACHPORT (-8)
#define EVFILT_USER (-10)
#define EVFILT_WORKLOOP (-17)
#define EV_ADD 0x1
#define EV_DELETE 0x2
#define EV_ENABLE 0x4
#define EV_DISABLE 0x8
#define EV_ONESHOT 0x10
#define EV_CLEAR 0x20
#define EV_RECEIPT 0x40
#define EV_DISPATCH 0x80
#define EV_UDATA_SPECIFIC 0x100
#define EV_ERROR 0x4000
#define NOTE_TRIGGER 0x01000000u
#define KF_IMMEDIATE 0x1
#define KF_ERROR_EVENTS 0x2
#define KF_WORKQ 0x20

#define WL_THREAD_REQUEST 0x1u
#define WL_SYNC_WAIT 0x4u
#define WL_SYNC_WAKE 0x8u
#define WL_COMMANDS 0xFu
#define WL_END_OWNERSHIP 0x20u
#define WL_DISCOVER_OWNER 0x80u
#define WL_IGNORE_ESTALE 0x100u
#define MAC_ESTALE 70

typedef struct {
    uint64_t ident;
    int16_t filter;
    uint16_t flags;
    int32_t priority;
    uint64_t user_data;
    uint32_t filter_flags, extra_flags;
    int64_t data;
    uint64_t extra[4];
} KernelEvent;

_Static_assert(sizeof(KernelEvent) == 72, "kevent_qos_s layout");

typedef struct EventNote {
    struct EventNote *next;
    KernelEvent event;
    int disabled, active;
    uint64_t deadline, period, stamp;
} EventNote;

typedef struct KernelQueue {
    struct KernelQueue *next;
    EventNote *notes;
    CONDITION_VARIABLE wake;
    int slot;
    uint64_t id;
    uint32_t owner;
    int servicing, waiters;
} KernelQueue;

static KernelQueue g_work_queue;
static KernelQueue *g_kqueues = &g_work_queue;
static int g_slot_count;
static uint64_t g_event_stamp;
static SRWLOCK g_lock = SRWLOCK_INIT;
static CONDITION_VARIABLE g_timer_wake = CONDITION_VARIABLE_INIT;
static int g_timer_running;
#define LOCK_KQUEUES() AcquireSRWLockExclusive(&g_lock)
#define UNLOCK_KQUEUES() ReleaseSRWLockExclusive(&g_lock)

static int qos_from_priority(int32_t priority) {
    uint32_t bit_index = ((uint32_t)priority >> 8) & 0x3F;
    return bit_index ? __builtin_ctz(bit_index) + 1 : 4;
}

static int get_note_bucket(const EventNote *note) {
    return ((uint32_t)note->event.priority & 0x02000000u) ? 7 : qos_from_priority(note->event.priority);
}

static int can_deliver(const KernelQueue *queue, const EventNote *note) {
    if (!note->active || note->disabled) {
        return 0;
    }
    if (note->event.filter == EVFILT_WORKLOOP) {
        return (note->event.filter_flags & WL_COMMANDS) == WL_THREAD_REQUEST && !queue->owner;
    }
    return 1;
}

static void service(KernelQueue *queue) {
    if (!queue->id || queue->servicing) {
        return;
    }
    int best = 0;
    for (EventNote *note = queue->notes; note; note = note->next) {
        if (can_deliver(queue, note) && qos_from_priority(note->event.priority) > best) {
            best = qos_from_priority(note->event.priority);
        }
    }
    if (!best) {
        return;
    }
    queue->servicing = 1;
    request_workloop_worker(queue, best);
}

static void activate_note(KernelQueue *queue, EventNote *note) {
    note->active = 1;
    if (note->disabled) {
        return;
    }
    if (queue == &g_work_queue) {
        request_event_worker(get_note_bucket(note));
    } else if (queue->id) {
        service(queue);
    } else {
        WakeAllConditionVariable(&queue->wake);
    }
}

static KernelQueue *find_workloop(uint64_t id, int create) {
    for (KernelQueue *queue = g_kqueues; queue; queue = queue->next) {
        if (queue->id == id && id) {
            return queue;
        }
    }
    if (!create) {
        return NULL;
    }
    KernelQueue *queue = allocate(1, sizeof *queue);
    queue->id = id;
    queue->next = g_work_queue.next;
    g_work_queue.next = queue;
    return queue;
}

static void free_workloop(KernelQueue *queue) {
    if (!queue->id || queue->notes || queue->servicing || queue->waiters) {
        return;
    }
    for (KernelQueue **link = &g_kqueues; *link; link = &(*link)->next) {
        if (*link == queue) {
            *link = queue->next;
            free(queue);
            return;
        }
    }
}

static CONDITION_VARIABLE g_io_wake = CONDITION_VARIABLE_INIT;
static int g_io_running;

static int is_io_waiting(const EventNote *note) {
    return (note->event.filter == EVFILT_READ || note->event.filter == EVFILT_WRITE) && !note->disabled &&
           !note->active;
}

static DWORD WINAPI io_thread(LPVOID context) {
    (void)context;
    int idle = 0;
    for (;;) {
        int armed = 0, fired = 0;
        LOCK_KQUEUES();
        for (KernelQueue *queue = g_kqueues; queue; queue = queue->next) {
            for (EventNote *note = queue->notes; note; note = note->next) {
                if (is_io_waiting(note)) {
                    int ready_events = note->event.filter == EVFILT_READ,
                        result = net_ready((int)note->event.ident, ready_events ? 1 : 4);
                    armed++;
                    if (!result) {
                        continue;
                    }
                    note->event.data = ready_events ? net_available((int)note->event.ident) : 65536;
                    if (result & 0x10) {
                        note->event.flags |= 0x8000;
                    } else {
                        note->event.flags &= ~0x8000;
                    }
                    fired++;
                    activate_note(queue, note);
                }
            }
        }
        if (!armed) {
            SleepConditionVariableSRW(&g_io_wake, &g_lock, INFINITE, 0);
            idle = 0;
        }
        UNLOCK_KQUEUES();
        if (armed) {
            idle = fired ? 0 : idle + 1;
            Sleep(idle < 200 ? 1 : 3);
        }
    }
    return 0;
}

static void wake_io_thread(void) {
    if (!g_io_running) {
        g_io_running = 1;
        CloseHandle(CreateThread(NULL, 0x40000, io_thread, NULL, 0, NULL));
    }
    WakeConditionVariable(&g_io_wake);
}

void kqueue_fd_closed(int fd) {
    LOCK_KQUEUES();
    for (KernelQueue *queue = g_kqueues; queue; queue = queue->next) {
        for (EventNote **link = &queue->notes; *link;) {
            EventNote *note = *link;
            if ((note->event.filter == EVFILT_READ || note->event.filter == EVFILT_WRITE) &&
                note->event.ident == (uint64_t)fd) {
                *link = note->next;
                free(note);
            } else {
                link = &note->next;
            }
        }
    }
    UNLOCK_KQUEUES();
}

static DWORD WINAPI timer_thread(LPVOID context) {
    (void)context;
    LOCK_KQUEUES();
    for (;;) {
        uint64_t now = mach_time_now(), next = ~0ull;
        for (KernelQueue *queue = g_kqueues; queue; queue = queue->next) {
            for (EventNote *note = queue->notes; note; note = note->next) {
                if (note->event.filter != EVFILT_TIMER || !note->deadline) {
                    continue;
                }
                if (note->deadline <= now) {
                    note->event.data = 1;
                    note->deadline = note->period ? now + note->period : 0;
                    activate_note(queue, note);
                }
                if (note->deadline && note->deadline < next) {
                    next = note->deadline;
                }
            }
        }
        wait_until(&g_timer_wake, &g_lock, next);
    }
    return 0;
}

static void start_note_timer(EventNote *note, const KernelEvent *event) {
    uint32_t flags = event->filter_flags;
    uint64_t value = (uint64_t)event->data;
    uint64_t nanoseconds = flags & 0x100 ? value
                           : flags & 1   ? value * 1000000000ull
                           : flags & 2   ? value * 1000ull
                           : flags & 4   ? value
                                         : value * 1000000ull;
    uint64_t now = mach_time_now();
    if (flags & 8) {
        if (!(flags & 0x180)) {
            FILETIME file_time;
            GetSystemTimePreciseAsFileTime(&file_time);
            uint64_t wall =
                ((((uint64_t)file_time.dwHighDateTime << 32) | file_time.dwLowDateTime) - 116444736000000000ull) * 100;
            nanoseconds = nanoseconds > wall ? now + (nanoseconds - wall) : now;
        }
        note->deadline = nanoseconds ? nanoseconds : 1;
        note->period = 0;
    } else {
        note->deadline = now + nanoseconds;
        note->period = (event->flags & EV_ONESHOT) ? 0 : (nanoseconds ? nanoseconds : 1000000);
    }
    note->active = 0;
    if (!g_timer_running) {
        g_timer_running = 1;
        CloseHandle(CreateThread(NULL, 0x40000, timer_thread, NULL, 0, NULL));
    }
    WakeConditionVariable(&g_timer_wake);
}

static EventNote **find_note(KernelQueue *queue, uint64_t ident, int filter, uint64_t user_data, int udata_specific) {
    EventNote **link = &queue->notes;
    for (; *link; link = &(*link)->next) {
        if ((*link)->event.ident == ident && (*link)->event.filter == filter &&
            (!udata_specific || (*link)->event.user_data == user_data)) {
            return link;
        }
    }
    return link;
}

static int check_workloop_state(KernelQueue *queue, KernelEvent *event) {
    uint32_t self = current_thread()->port & ~3u;
    if ((event->filter_flags & WL_END_OWNERSHIP) && queue->owner == self) {
        queue->owner = 0;
    }
    uint64_t addr = event->extra[1], mask = event->extra[2], want = event->extra[3];
    if (!addr) {
        return 0;
    }
    uint64_t value = __atomic_load_n((uint64_t *)addr, __ATOMIC_SEQ_CST);
    if ((value & mask) != (want & mask)) {
        event->extra[3] = value;
        return MAC_ESTALE;
    }
    if (event->filter_flags & WL_DISCOVER_OWNER) {
        queue->owner = (uint32_t)value & ~3u;
    }
    return 0;
}

static int apply_change(KernelQueue *queue, KernelEvent *event) {
    int port_ready = event->filter == EVFILT_MACHPORT && !(event->flags & EV_DELETE)
                         ? mach_port_has_msgs((uint32_t)event->ident)
                         : 0;
    int is_workloop = event->filter == EVFILT_WORKLOOP;
    LOCK_KQUEUES();
    int is_user = is_workloop ? 0 : (event->flags & EV_UDATA_SPECIFIC) != 0;
    EventNote **link = find_note(queue, event->ident, event->filter, event->user_data, is_user), *note = *link;
    LOG_TRACE("kevent change: wl %#llx filter %d ident %#llx flags %#x fflags %#x data %lld qos %#x%s",
              TO_ULL(queue->id), event->filter, TO_ULL(event->ident), event->flags, event->filter_flags,
              (long long)event->data, event->priority, note ? "" : " (new)");
    if (is_workloop) {
        int error = check_workloop_state(queue, event);
        if (error) {
            LOG_TRACE("  stale: value is now %#llx", TO_ULL(event->extra[3]));
            service(queue);
            UNLOCK_KQUEUES();
            return (event->filter_flags & WL_IGNORE_ESTALE) ? 0 : error;
        }
    }
    if (event->flags & EV_DELETE) {
        if (note) {
            *link = note->next;
            free(note);
            if (is_workloop) {
                WakeAllConditionVariable(&queue->wake);
            }
        }
        service(queue);
        if (!is_workloop) {
            free_workloop(queue);
        }
        UNLOCK_KQUEUES();
        return note ? 0 : MAC_ENOENT;
    }
    int fresh = !note;
    if (!note) {
        if (!(event->flags & EV_ADD)) {
            UNLOCK_KQUEUES();
            return MAC_ENOENT;
        }
        note = allocate(1, sizeof *note);
        note->event = *event;
        note->next = queue->notes;
        queue->notes = note;
        if (event->filter == EVFILT_USER) {
            note->event.filter_flags = event->filter_flags & 0x00FFFFFF;
        }
    } else if (is_workloop && (event->filter_flags & WL_COMMANDS) == WL_SYNC_WAIT &&
               (note->event.filter_flags & WL_COMMANDS) == WL_SYNC_WAKE) {
        service(queue);
        UNLOCK_KQUEUES();
        return 0;
    } else {
        note->event.user_data = event->user_data;
        if (event->priority) {
            note->event.priority = event->priority;
        }
        if (is_workloop) {
            note->event.filter_flags = event->filter_flags;
            memcpy(note->event.extra, event->extra, sizeof event->extra);
        } else if (event->flags & EV_ADD) {
            note->event.flags = event->flags;
            if (event->filter != EVFILT_USER) {
                note->event.filter_flags = event->filter_flags;
                memcpy(note->event.extra, event->extra, sizeof event->extra);
            }
        }
    }
    if (event->flags & EV_DISABLE) {
        note->disabled = 1;
    } else if (event->flags & (EV_ENABLE | EV_ADD)) {
        note->disabled = 0;
    }
    switch (event->filter) {
        case EVFILT_USER:
            if (!fresh) {
                uint32_t value = event->filter_flags & 0x00FFFFFF;
                switch (event->filter_flags & 0xC0000000u) {
                    case 0x40000000u:
                        note->event.filter_flags &= value;
                        break;
                    case 0x80000000u:
                        note->event.filter_flags |= value;
                        break;
                    case 0xC0000000u:
                        note->event.filter_flags = value;
                        break;
                }
            }
            if (event->filter_flags & NOTE_TRIGGER) {
                note->event.data = event->data;
                note->active = 1;
            }
            break;
        case EVFILT_TIMER:
            if (event->flags & EV_ADD) {
                start_note_timer(note, event);
            }
            break;
        case EVFILT_MACHPORT:
            if (port_ready) {
                note->active = 1;
            }
            break;
        case EVFILT_WORKLOOP: {
            uint32_t command = event->filter_flags & WL_COMMANDS;
            if (command == WL_THREAD_REQUEST) {
                note->active = 1;
            } else if (command == WL_SYNC_WAKE) {
                WakeAllConditionVariable(&queue->wake);
            } else if (command == WL_SYNC_WAIT) {
                uint64_t ident = event->ident;
                service(queue);
                queue->waiters++;
                for (;;) {
                    EventNote *other_note = *find_note(queue, ident, EVFILT_WORKLOOP, 0, 0);
                    if (!other_note || (other_note->event.filter_flags & WL_COMMANDS) == WL_SYNC_WAKE) {
                        break;
                    }
                    SleepConditionVariableSRW(&queue->wake, &g_lock, INFINITE, 0);
                }
                queue->waiters--;
                UNLOCK_KQUEUES();
                return 0;
            }
            break;
        }
        case EVFILT_READ:
        case EVFILT_WRITE:
            note->active = 0;
            wake_io_thread();
            break;
    }
    if (note->active) {
        activate_note(queue, note);
    }
    service(queue);
    UNLOCK_KQUEUES();
    return 0;
}

void kqueue_port_ready(uint32_t port, const uint32_t *sets, int nsets) {
    LOCK_KQUEUES();
    for (KernelQueue *queue = g_kqueues; queue; queue = queue->next) {
        for (EventNote *note = queue->notes; note; note = note->next) {
            if (note->event.filter != EVFILT_MACHPORT) {
                continue;
            }
            int found = note->event.ident == port;
            for (int k = 0; !found && k < nsets; k++) {
                found = note->event.ident == sets[k];
            }
            if (found) {
                activate_note(queue, note);
            }
        }
    }
    UNLOCK_KQUEUES();
}

static void rearm_port_note(KernelQueue *queue, const KernelEvent *event, int enable) {
    LOCK_KQUEUES();
    EventNote *note = *find_note(queue, event->ident, event->filter, event->user_data, 1);
    if (note) {
        if (enable) {
            note->disabled = 0;
        }
        if (!enable || note->active) {
            activate_note(queue, note);
        }
    }
    UNLOCK_KQUEUES();
}

static int collect_events(KernelQueue *queue, int bucket, KernelEvent *out, int max, uint64_t data,
                          uint64_t data_size) {
    int count = 0;
    uint64_t used = 0;
    uint64_t stamp = (uint64_t)InterlockedIncrement64((LONG64 *)&g_event_stamp);
    while (count < max) {
        LOCK_KQUEUES();
        EventNote **link = &queue->notes, *note = NULL;
        for (; *link; link = &(*link)->next) {
            if (can_deliver(queue, *link) && (*link)->stamp != stamp &&
                (bucket < 0 || get_note_bucket(*link) == bucket)) {
                note = *link;
                break;
            }
        }
        if (!note) {
            UNLOCK_KQUEUES();
            break;
        }
        note->stamp = stamp;
        KernelEvent event = note->event;
        event.flags &= ~(EV_ADD | EV_ENABLE | EV_DISABLE | EV_RECEIPT | 0x200);
        int level = event.filter == EVFILT_WORKLOOP ||
                    (event.filter == EVFILT_USER && !(event.flags & (EV_CLEAR | EV_DISPATCH | EV_ONESHOT)));
        if (!level) {
            note->active = 0;
        }
        if ((event.filter == EVFILT_READ || event.filter == EVFILT_WRITE) &&
            !(event.flags & (EV_DISPATCH | EV_ONESHOT))) {
            wake_io_thread();
        }
        if (event.flags & EV_DISPATCH) {
            note->disabled = 1;
        }
        if (event.flags & EV_ONESHOT) {
            *link = note->next;
            free(note);
        }
        UNLOCK_KQUEUES();
        if (event.filter == EVFILT_MACHPORT) {
            event.data = (int64_t)event.ident;
            if (event.filter_flags & 2) {
                uint64_t buffer = event.extra[0], size = event.extra[1];
                int owns_buffer = buffer != 0;
                if (!owns_buffer) {
                    buffer = data + used;
                    size = data_size > used ? data_size - used : 0;
                }
                uint32_t kernel_result = mach_receive((uint32_t)event.ident, (uint8_t *)buffer, size,
                                                      (uint64_t)event.filter_flags | 0x100, 0);
                if (kernel_result == MACH_RCV_TIMED_OUT || kernel_result == MACH_RCV_INVALID_NAME) {
                    rearm_port_note(queue, &event, 1);
                    continue;
                }
                uint32_t msize = ((uint32_t *)buffer)[1];
                event.filter_flags = kernel_result;
                event.extra[0] = buffer;
                event.extra[1] = kernel_result ? msize : msize + ((uint32_t *)(buffer + msize))[1];
                event.data = (int64_t)((uint32_t *)buffer)[3];
                if (!kernel_result && !owns_buffer) {
                    used = (used + event.extra[1] + 15) & ~15ull;
                }
                if (mach_port_has_msgs((uint32_t)event.ident)) {
                    rearm_port_note(queue, &event, 0);
                }
            }
        }
        LOG_TRACE("kevent deliver: wl %#llx filter %d ident %#llx fflags %#x data %lld", TO_ULL(queue->id),
                  event.filter, TO_ULL(event.ident), event.filter_flags, (long long)event.data);
        out[count++] = event;
    }
    return count;
}

int kqueue_collect_workq(int bucket, uint64_t events, int max, uint64_t data, uint64_t data_size) {
    return collect_events(&g_work_queue, bucket, (KernelEvent *)events, max, data, data_size);
}

int kqueue_collect_workloop(void *queue_handle, uint64_t events, int max, uint64_t data, uint64_t data_size) {
    *(uint64_t *)(events - 8) = ((KernelQueue *)queue_handle)->id;
    return collect_events(queue_handle, -1, (KernelEvent *)events, max, data, data_size);
}

int kqueue_release_workloop(void *queue_handle) {
    KernelQueue *queue = queue_handle;
    LOCK_KQUEUES();
    for (EventNote *note = queue->notes; note; note = note->next) {
        if (can_deliver(queue, note)) {
            UNLOCK_KQUEUES();
            return 0;
        }
    }
    queue->servicing = 0;
    free_workloop(queue);
    UNLOCK_KQUEUES();
    return 1;
}

void kqueue_return_changes(void *queue_handle, uint64_t events, int count) {
    for (int i = 0; i < count; i++) {
        int error = apply_change(queue_handle ? queue_handle : &g_work_queue, &((KernelEvent *)events)[i]);
        if (error) {
            LOG_TRACE("kevent return change failed: %d", error);
        }
    }
}

static KernelQueue *find_kqueue_slot(int slot) {
    for (KernelQueue *queue = g_kqueues; queue; queue = queue->next) {
        if (queue->slot == slot) {
            return queue;
        }
    }
    return NULL;
}

int64_t kqueue_create(void) {
    KernelQueue *queue = allocate(1, sizeof *queue);
    LOCK_KQUEUES();
    queue->slot = ++g_slot_count;
    queue->next = g_work_queue.next;
    g_work_queue.next = queue;
    UNLOCK_KQUEUES();
    return queue->slot;
}

void kqueue_close(int64_t slot) {
    LOCK_KQUEUES();
    for (KernelQueue **link = &g_kqueues; *link; link = &(*link)->next) {
        if ((*link)->slot == slot && slot) {
            KernelQueue *queue = *link;
            *link = queue->next;
            for (EventNote *note = queue->notes; note;) {
                EventNote *x = note->next;
                free(note);
                note = x;
            }
            free(queue);
            break;
        }
    }
    UNLOCK_KQUEUES();
}

static void load_events(KernelEvent *k, int count, const uint8_t *bytes) {
    if (count != 363 && count != 369) {
        memcpy(k, bytes, 72);
        return;
    }
    memset(k, 0, sizeof *k);
    memcpy(&k->ident, bytes, 8);
    memcpy(&k->filter, bytes + 8, 2);
    memcpy(&k->flags, bytes + 10, 2);
    memcpy(&k->filter_flags, bytes + 12, 4);
    memcpy(&k->data, bytes + 16, 8);
    memcpy(&k->user_data, bytes + 24, 8);
    if (count == 369) {
        memcpy(k->extra, bytes + 32, 16);
    }
}

static void store_events(const KernelEvent *k, int count, uint8_t *bytes) {
    if (count != 363 && count != 369) {
        memcpy(bytes, k, 72);
        return;
    }
    memcpy(bytes, &k->ident, 8);
    memcpy(bytes + 8, &k->filter, 2);
    memcpy(bytes + 10, &k->flags, 2);
    memcpy(bytes + 12, &k->filter_flags, 4);
    memcpy(bytes + 16, &k->data, 8);
    memcpy(bytes + 24, &k->user_data, 8);
    if (count == 369) {
        memcpy(bytes + 32, k->extra, 16);
    }
}

int64_t sys_kqueue(int number, SyscallArgs *args) {
    uint64_t *address_inout = args->a;
    int change_count = (int)address_inout[2], event_count = (int)address_inout[4],
        event_size = number == 363   ? 32
                     : number == 369 ? 48
                                     : 72;
    uint32_t flags = number == 363 ? 0 : number == 369 ? (uint32_t)address_inout[5] : (uint32_t)address_inout[7];
    uint64_t timeout_address = number == 363 ? address_inout[5] : number == 369 ? address_inout[6] : 0;
    uint64_t data = number >= 374 ? address_inout[5] : 0,
             data_size = data && address_inout[6] ? *(uint64_t *)address_inout[6] : 0;
    KernelQueue *queue;
    if (number == 375) {
        LOCK_KQUEUES();
        queue = find_workloop(address_inout[0], 1);
        UNLOCK_KQUEUES();
    } else if (flags & KF_WORKQ) {
        queue = &g_work_queue;
    } else {
        int slot = fd_get_kqueue((int)address_inout[0]);
        if (slot < 0) {
            return -MAC_EBADF;
        }
        LOCK_KQUEUES();
        queue = find_kqueue_slot(slot);
        UNLOCK_KQUEUES();
        if (!queue) {
            return -MAC_EBADF;
        }
    }
    if (number == 375) {
        LOG_TRACE("kevent_id %#llx: %d changes, %d events, flags %#x", TO_ULL(address_inout[0]), change_count,
                  event_count, flags);
    }
    int received = 0, err = 0;
    if (queue->id) {
        LOCK_KQUEUES();
        queue->waiters++;
        UNLOCK_KQUEUES();
    }
    for (int i = 0; i < change_count && !err; i++) {
        KernelEvent event;
        load_events(&event, number, (uint8_t *)address_inout[1] + i * event_size);
        int error = apply_change(queue, &event);
        if (error || (event.flags & EV_RECEIPT)) {
            if (received < event_count) {
                event.flags |= EV_ERROR;
                event.data = error;
                store_events(&event, number, (uint8_t *)address_inout[3] + received++ * event_size);
            } else if (error) {
                err = error;
            }
        }
    }
    if (err || received || event_count <= 0 || (flags & KF_ERROR_EVENTS)) {
        goto done;
    }
    int immediate = (flags & KF_IMMEDIATE) || queue == &g_work_queue || queue->id;
    ULONGLONG end = 0;
    if (timeout_address) {
        int64_t *time_spec = (int64_t *)timeout_address;
        uint64_t nanoseconds = (uint64_t)time_spec[0] > 1000000000ull
                                   ? 1000000000000000000ull
                                   : (uint64_t)time_spec[0] * 1000000000ull + (uint64_t)time_spec[1];
        if (!nanoseconds) {
            immediate = 1;
        }
        end = mach_time_now() + nanoseconds;
    }
    KernelEvent out[32];
    if (event_count > 32) {
        event_count = 32;
    }
    for (;;) {
        received =
            collect_events(queue, queue == &g_work_queue && current_thread()->bucket ? current_thread()->bucket : -1,
                           out, event_count, data, data_size);
        if (received || immediate) {
            break;
        }
        if (timeout_address && mach_time_now() >= end) {
            break;
        }
        LOCK_KQUEUES();
        int ready = 0;
        for (EventNote *note = queue->notes; note; note = note->next) {
            if (can_deliver(queue, note)) {
                ready = 1;
            }
        }
        if (!ready) {
            wait_until(&queue->wake, &g_lock, timeout_address ? end : 0);
        }
        UNLOCK_KQUEUES();
    }
    for (int i = 0; i < received; i++) {
        store_events(&out[i], number, (uint8_t *)address_inout[3] + i * event_size);
    }
done:
    if (queue->id) {
        LOCK_KQUEUES();
        queue->waiters--;
        free_workloop(queue);
        UNLOCK_KQUEUES();
    }
    return err ? -err : received;
}
