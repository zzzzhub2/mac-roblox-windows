#include "kernel.h"
#include "functions.h"

#define TO_ULL(x) ((unsigned long long)(x))
static DWORD g_current_thread_slot = TLS_OUT_OF_INDEXES;
static volatile LONG64 g_next_thread_id = 0x1000;
static uint64_t g_thread_start, g_worker_start;
static uint32_t g_pthread_size, g_thread_data_offset, g_thread_port_offset;

extern void enter_mac(uint64_t *regs, uint64_t *host_rsp);

static void register_thread(MacThread *t);

MacThread *current_thread(void) {
    MacThread *thread = g_current_thread_slot == TLS_OUT_OF_INDEXES ? NULL : TlsGetValue(g_current_thread_slot);
    if (!thread) {
        if (g_current_thread_slot == TLS_OUT_OF_INDEXES) {
            g_current_thread_slot = TlsAlloc();
        }
        thread = allocate(1, sizeof *thread);
        thread->tid = (uint64_t)InterlockedIncrement64(&g_next_thread_id);
        thread->port = mach_new_thread_port();
        register_thread(thread);
        TlsSetValue(g_current_thread_slot, thread);
    }
    return thread;
}

static MacThread *g_all_threads;
static SRWLOCK g_threads_lock = SRWLOCK_INIT;

static void register_thread(MacThread *thread) {
    thread->windows_id = GetCurrentThreadId();
    AcquireSRWLockExclusive(&g_threads_lock);
    thread->next = g_all_threads;
    g_all_threads = thread;
    ReleaseSRWLockExclusive(&g_threads_lock);
}

static void unregister_thread(MacThread *thread) {
    AcquireSRWLockExclusive(&g_threads_lock);
    for (MacThread **link = &g_all_threads; *link; link = &(*link)->next) {
        if (*link == thread) {
            *link = thread->next;
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_threads_lock);
}

typedef struct {
    uint64_t start;
    uint16_t length, recover;
    uint32_t flags;
} RestartRange;

static RestartRange g_restart_ranges[32];
static int g_restart_range_count;

void set_restart_ranges(const void *ranges, int count) {
    if (count > 32) {
        count = 32;
    }
    memcpy(g_restart_ranges, ranges, count * sizeof(RestartRange));
    g_restart_range_count = count;
}

void sync_restart_ranges(void) {
    AcquireSRWLockShared(&g_threads_lock);
    for (MacThread *thread = g_all_threads; thread; thread = thread->next) {
        if (thread->windows_id == GetCurrentThreadId()) {
            continue;
        }
        HANDLE handle =
            OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_SET_CONTEXT, FALSE, thread->windows_id);
        if (!handle) {
            continue;
        }
        if (SuspendThread(handle) != (DWORD)-1) {
            CONTEXT registers;
            registers.ContextFlags = CONTEXT_CONTROL;
            if (GetThreadContext(handle, &registers)) {
                for (int i = 0; i < g_restart_range_count; i++) {
                    if (registers.Rip >= g_restart_ranges[i].start &&
                        registers.Rip < g_restart_ranges[i].start + g_restart_ranges[i].length) {
                        registers.Rip = g_restart_ranges[i].start + g_restart_ranges[i].recover;
                        SetThreadContext(handle, &registers);
                        break;
                    }
                }
            }
            ResumeThread(handle);
        }
        CloseHandle(handle);
    }
    ReleaseSRWLockShared(&g_threads_lock);
}

static MacThread *find_thread_by_port(uint32_t port) {
    for (MacThread *thread = g_all_threads; thread; thread = thread->next) {
        if (thread->port == port) {
            return thread;
        }
    }
    return NULL;
}

void park_thread(MacThread *thread) {
    InterlockedExchange(&thread->parked, 1);
    for (LONG value; (value = thread->suspend_requested) != 0;) {
        WaitOnAddress(&thread->suspend_requested, &value, sizeof value, INFINITE);
    }
    InterlockedExchange(&thread->parked, 0);
}

int suspend_thread_port(uint32_t port) {
    AcquireSRWLockShared(&g_threads_lock);
    MacThread *thread = find_thread_by_port(port);
    if (!thread || thread->windows_id == GetCurrentThreadId()) {
        ReleaseSRWLockShared(&g_threads_lock);
        return KERN_INVALID_ARGUMENT;
    }
    if (InterlockedIncrement(&thread->suspend_requested) == 1) {
        HANDLE handle = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, thread->windows_id);
        for (int tries = 0; handle; tries++) {
            CONTEXT registers;
            registers.ContextFlags = CONTEXT_CONTROL;
            if (SuspendThread(handle) == (DWORD)-1) {
                break;
            }
            BOOL ok = GetThreadContext(handle, &registers);
            if (thread->call_class || thread->parked) {
                ResumeThread(handle);
                break;
            }
            if ((ok && is_mac_code(registers.Rip)) || tries > 400) {
                thread->hard_suspend_count = 1;
                break;
            }
            ResumeThread(handle);
            if (tries < 50) {
                SwitchToThread();
            } else {
                Sleep(1);
            }
        }
        if (handle) {
            CloseHandle(handle);
        }
    }
    ReleaseSRWLockShared(&g_threads_lock);
    return 0;
}

int resume_thread_port(uint32_t port) {
    AcquireSRWLockShared(&g_threads_lock);
    MacThread *thread = find_thread_by_port(port);
    int result = KERN_FAILURE;
    if (thread && thread->suspend_requested > 0) {
        result = 0;
        if (InterlockedDecrement(&thread->suspend_requested) == 0) {
            if (thread->hard_suspend_count) {
                thread->hard_suspend_count = 0;
                HANDLE handle = OpenThread(THREAD_SUSPEND_RESUME, FALSE, thread->windows_id);
                if (handle) {
                    ResumeThread(handle);
                    CloseHandle(handle);
                }
            }
            WakeByAddressAll((void *)&thread->suspend_requested);
        }
    }
    ReleaseSRWLockShared(&g_threads_lock);
    return result;
}

int get_thread_state(uint32_t port, uint64_t output[21]) {
    AcquireSRWLockShared(&g_threads_lock);
    MacThread *thread = find_thread_by_port(port);
    CONTEXT registers;
    registers.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
    int ok = 0;
    if (thread && (thread->call_class || thread->parked) && thread->context) {
        registers = *thread->context;
        ok = 1;
    } else if (thread) {
        HANDLE handle = OpenThread(THREAD_GET_CONTEXT, FALSE, thread->windows_id);
        if (handle) {
            ok = GetThreadContext(handle, &registers) != 0;
            CloseHandle(handle);
        }
    }
    ReleaseSRWLockShared(&g_threads_lock);
    if (!ok) {
        return KERN_INVALID_ARGUMENT;
    }
    uint64_t registers_out[21] = {registers.Rax,
                                  registers.Rbx,
                                  registers.Rcx,
                                  registers.Rdx,
                                  registers.Rdi,
                                  registers.Rsi,
                                  registers.Rbp,
                                  registers.Rsp,
                                  registers.R8,
                                  registers.R9,
                                  registers.R10,
                                  registers.R11,
                                  registers.R12,
                                  registers.R13,
                                  registers.R14,
                                  registers.R15,
                                  registers.Rip,
                                  registers.EFlags,
                                  0x2B,
                                  0,
                                  0};
    memcpy(output, registers_out, sizeof registers_out);
    return 0;
}

void dump_all_threads(void) {
    AcquireSRWLockShared(&g_threads_lock);
    for (MacThread *thread = g_all_threads; thread; thread = thread->next) {
        if (thread->windows_id == GetCurrentThreadId()) {
            continue;
        }
        HANDLE handle = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, thread->windows_id);
        if (!handle) {
            continue;
        }
        CONTEXT registers;
        registers.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
        int ok = 0;
        if (SuspendThread(handle) != (DWORD)-1) {
            ok = GetThreadContext(handle, &registers) != 0;
            ResumeThread(handle);
        }
        CloseHandle(handle);
        if (!ok) {
            continue;
        }
        int is_in_call = thread->call_class;
        LOG_ERROR("---- thread %lu (kind %d, port %#x)%s", thread->windows_id, thread->kind, thread->port,
                  is_in_call ? "" : " running");
        if (is_in_call) {
            LOG_ERROR("  in %s call %d", is_in_call == 1 ? "mach" : "bsd", thread->call_number);
        }
        print_stack(is_in_call ? thread->call_rip : registers.Rip, is_in_call ? thread->call_rbp : registers.Rbp, 28);
    }
    ReleaseSRWLockShared(&g_threads_lock);
}

int64_t sys_thread_selfid(void) {
    return (int64_t)current_thread()->tid;
}

static void commit_whole_stack(uint64_t top) {
    uint64_t page_address = top - 0x1000, low = top > 0x4000000 ? top - 0x4000000 : 0;
    while (page_address > low) {
        MEMORY_BASIC_INFORMATION region_info;
        if (!VirtualQuery((void *)page_address, &region_info, sizeof region_info)) {
            break;
        }
        if (region_info.State == MEM_COMMIT) {
            if ((region_info.Protect & 0xFF) != PAGE_READWRITE) {
                break;
            }
        } else if (!vm_fault(page_address, 1)) {
            break;
        }
        page_address -= 0x1000;
    }
    LOG_TRACE("stack %#llx: %llu KB resident", TO_ULL(top), TO_ULL((top - page_address - 0x1000) >> 10));
}

static void set_windows_stack_limits(uint64_t low, uint64_t top) {
    NT_TIB *thread_info = (NT_TIB *)NtCurrentTeb();
    thread_info->StackLimit = (void *)low;
    thread_info->StackBase = (void *)top;
}

static _Noreturn void forget_exited_thread(MacThread *thread) {
    set_windows_stack_limits(thread->host_low, thread->host_top);
    if (thread->free_size) {
        vm_unmap(thread->free_addr, thread->free_size);
    }
    if (thread->join_addr > 0xFFFFFFFFull) {
        InterlockedExchange((LONG *)thread->join_addr, 0);
        WakeByAddressAll((void *)thread->join_addr);
    } else if (thread->join_addr) {
        signal_semaphore_port((uint32_t)thread->join_addr);
    }
    unregister_thread(thread);
    free(thread);
    ExitThread(0);
}

static void switch_to_mac_stack(MacThread *thread) {
    NT_TIB *thread_info = (NT_TIB *)NtCurrentTeb();
    thread->host_low = (uint64_t)thread_info->StackLimit;
    thread->host_top = (uint64_t)thread_info->StackBase;

    set_windows_stack_limits(0x10000, 0x7FFFFFFE0000ull);
}

static DWORD WINAPI pthread_thread(LPVOID context) {
    MacThread *thread = context;
    register_thread(thread);
    TlsSetValue(g_current_thread_slot, thread);
    set_thread_data((void *)(thread->pthread + g_thread_data_offset));
    uint64_t regs[8] = {thread->entry, thread->rsp,  thread->pthread, thread->port,
                        thread->arg2,  thread->arg3, thread->arg4,    thread->arg5};
    switch_to_mac_stack(thread);
    enter_mac(regs, &thread->host_rsp);
    return 0;
}

static int start_windows_thread(MacThread *thread) {
    HANDLE handle = CreateThread(NULL, HOST_STACK, pthread_thread, thread, STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
    if (!handle) {
        return 0;
    }
    CloseHandle(handle);
    return 1;
}

static MacThread *create_thread_record(void) {
    current_thread();
    MacThread *thread = allocate(1, sizeof *thread);
    thread->tid = (uint64_t)InterlockedIncrement64(&g_next_thread_id);
    thread->port = mach_new_thread_port();
    return thread;
}

int64_t sys_bsdthread_register(SyscallArgs *args) {
    g_thread_start = args->a[0];
    g_worker_start = args->a[1];
    g_pthread_size = (uint32_t)args->a[2];
    uint8_t *bytes = (uint8_t *)args->a[3];
    g_thread_data_offset = *(uint32_t *)(bytes + 0x18);
    g_thread_port_offset = *(uint32_t *)(bytes + 0x20);
    *(uint64_t *)(bytes + 0x10) = 0x8ff;
    *(uint64_t *)(bytes + 0x24) = 0;
    *(uint32_t *)(bytes + 0x2C) = 0x102;
    LOG_INFO("pthread registered: thread_start %#llx, wqthread %#llx, pthread size %#x, tsd +%#x",
             TO_ULL(g_thread_start), TO_ULL(g_worker_start), g_pthread_size, g_thread_data_offset);

    return 0x400000DF;
}

int64_t sys_bsdthread_create(SyscallArgs *args) {
    MacThread *thread = create_thread_record();
    thread->kind = 1;
    thread->pthread = args->a[3];
    thread->entry = g_thread_start;
    thread->rsp = (args->a[2] & ~15ull) - 128;
    thread->arg2 = args->a[0];
    thread->arg3 = args->a[1];
    thread->arg4 = 0x80000;
    thread->arg5 = (args->a[4] & 0xFFFFFFFF) | 0x10000000;
    commit_whole_stack(args->a[2] & ~15ull);
    vm_touch(thread->pthread, g_pthread_size, 1);
    *(uint32_t *)(thread->pthread + g_thread_data_offset + g_thread_port_offset) = thread->port;
    LOG_INFO("thread: start %#llx stack %#llx pthread %#llx flags %#llx", TO_ULL(args->a[0]), TO_ULL(args->a[2]),
             TO_ULL(args->a[3]), TO_ULL(args->a[4]));
    LOG_TRACE("bsdthread_create func %#llx -> tid %#llx", TO_ULL(args->a[0]), TO_ULL(thread->tid));
    if (args->a[4] & 0x20000000) {
        LOG_WARNING("bsdthread_create: suspended start requested");
    }
    if (!start_windows_thread(thread)) {
        free(thread);
        return -MAC_EAGAIN;
    }
    return (int64_t)args->a[3];
}

int64_t sys_bsdthread_terminate(SyscallArgs *args) {
    MacThread *thread = current_thread();
    thread->free_addr = args->a[0];
    thread->free_size = args->a[1];
    thread->join_addr = args->a[3];
    if (!thread->host_rsp) {
        ExitThread(0);
    }
    args->registers_replaced = 1;
    args->context->Rip = (uint64_t)forget_exited_thread;
    args->context->Rsp = thread->host_rsp;
    args->context->Rcx = (uint64_t)thread;
    return 0;
}

int64_t sys_bsdthread_ctl(SyscallArgs *args) {
    switch (args->a[0]) {
        case 0x100:
        case 0x200:
        case 0x400:
        case 0x800:
        case 0x1000:
        case 0x2000:
        case 0x4000:
        case 0x8000:
            return 0;
    }
    LOG_TRACE("bsdthread_ctl %#llx ignored", TO_ULL(args->a[0]));
    return 0;
}

#define WQ_STACK 0x80000ull
#define WQ_EVENTS 16
#define WQ_DATA 0x8000ull
#define FLAG_QOS 0x4000
#define FLAG_OVERCOMMIT 0x10000
#define FLAG_REUSE 0x20000
#define FLAG_NEWSPI 0x40000
#define FLAG_KEVENT 0x80000
#define FLAG_MANAGER 0x100000
#define FLAG_TSD 0x200000
#define FLAG_WORKLOOP 0x400000

enum { BUCKET_MANAGER = 7, NBUCKET = 8 };

static SRWLOCK g_work_lock = SRWLOCK_INIT;
static CONDITION_VARIABLE g_work_wake = CONDITION_VARIABLE_INIT;
static int g_requests[7][2];
static int g_event_requests[NBUCKET], g_event_busy[NBUCKET];

static struct {
    void *kq;
    int qos;
} g_waiting_workloops[4096];

static int g_waiting_workloop_count;
static int g_idle_workers, g_worker_count;

int64_t sys_workq_open(SyscallArgs *args) {
    (void)args;
    return 0;
}

static int qos_from_priority(uint64_t prio) {
    uint32_t bit_index = (uint32_t)(prio >> 8) & 0x3F;
    return bit_index ? __builtin_ctz(bit_index) + 1 : 4;
}

static uint32_t take_work(int *bucket, void **workloop_out) {
    *bucket = 0;
    *workloop_out = NULL;
    if (g_waiting_workloop_count) {
        int bucket_index = 0;
        for (int i = 1; i < g_waiting_workloop_count; i++) {
            if (g_waiting_workloops[i].qos > g_waiting_workloops[bucket_index].qos) {
                bucket_index = i;
            }
        }
        int qos = g_waiting_workloops[bucket_index].qos;
        *workloop_out = g_waiting_workloops[bucket_index].kq;
        memmove(&g_waiting_workloops[bucket_index], &g_waiting_workloops[bucket_index + 1],
                (size_t)(g_waiting_workloop_count - bucket_index - 1) * sizeof g_waiting_workloops[0]);
        g_waiting_workloop_count--;
        return FLAG_NEWSPI | FLAG_TSD | FLAG_KEVENT | FLAG_WORKLOOP | FLAG_QOS | (uint32_t)qos;
    }
    for (int bucket_index = NBUCKET - 1; bucket_index >= 1; bucket_index--) {
        if (g_event_requests[bucket_index] && !g_event_busy[bucket_index]) {
            g_event_requests[bucket_index] = 0;
            g_event_busy[bucket_index] = 1;
            *bucket = bucket_index;
            return FLAG_NEWSPI | FLAG_TSD | FLAG_KEVENT |
                   (bucket_index == BUCKET_MANAGER ? FLAG_MANAGER : (FLAG_QOS | (uint32_t)bucket_index));
        }
    }
    for (int qos = 6; qos >= 1; qos--) {
        for (int overcommit = 1; overcommit >= 0; overcommit--) {
            if (g_requests[qos][overcommit]) {
                g_requests[qos][overcommit]--;
                return FLAG_NEWSPI | FLAG_TSD | FLAG_QOS | (uint32_t)qos | (overcommit ? FLAG_OVERCOMMIT : 0);
            }
        }
    }
    return 0;
}

static int count_pending_work(void) {
    int count = g_waiting_workloop_count;
    for (int bucket_index = 1; bucket_index < NBUCKET; bucket_index++) {
        if (g_event_requests[bucket_index] && !g_event_busy[bucket_index]) {
            count++;
        }
    }
    for (int qos = 1; qos < 7; qos++) {
        count += g_requests[qos][0] + g_requests[qos][1];
    }
    return count;
}

static void wait_for_work(MacThread *thread, uint32_t extra, uint64_t regs[8]) {
    uint64_t events = ((thread->pthread - WQ_EVENTS * 72) & ~63ull) - 64, data = events - 64 - WQ_DATA;
    for (;;) {
        int bucket = 0, count = 0;
        uint32_t flags;
        void *workloop = thread->workloop;
        if (workloop) {
            count = kqueue_collect_workloop(workloop, events, WQ_EVENTS, data, WQ_DATA);
            if (!count && !kqueue_release_workloop(workloop)) {
                continue;
            }
            if (!count) {
                thread->workloop = NULL;
                continue;
            }
            flags = thread->workloop_flags;
        } else {
            AcquireSRWLockExclusive(&g_work_lock);
            while (!(flags = take_work(&bucket, &workloop))) {
                g_idle_workers++;
                SleepConditionVariableSRW(&g_work_wake, &g_work_lock, INFINITE, 0);
                g_idle_workers--;
            }
            ReleaseSRWLockExclusive(&g_work_lock);
            if (workloop) {
                thread->workloop = workloop;
                thread->workloop_flags = flags;
                continue;
            }
            if (flags & FLAG_KEVENT) {
                count = kqueue_collect_workq(bucket, events, WQ_EVENTS, data, WQ_DATA);
                thread->bucket = bucket;
                if (!count) {
                    AcquireSRWLockExclusive(&g_work_lock);
                    g_event_busy[bucket] = 0;
                    thread->bucket = 0;
                    if (g_event_requests[bucket]) {
                        WakeConditionVariable(&g_work_wake);
                    }
                    ReleaseSRWLockExclusive(&g_work_lock);
                    continue;
                }
            }
        }
        uint64_t rsp = (flags & FLAG_KEVENT) ? data - 0x100 : thread->pthread - 0x100;
        regs[0] = g_worker_start;
        regs[1] = rsp & ~15ull;
        regs[2] = thread->pthread;
        regs[3] = thread->port;
        regs[4] = thread->stack_lo;
        regs[5] = (flags & FLAG_KEVENT) ? events : 0;
        regs[6] = flags | extra;
        regs[7] = (uint64_t)count;
        return;
    }
}

static DWORD WINAPI worker_thread(LPVOID context) {
    MacThread *thread = context;
    register_thread(thread);
    TlsSetValue(g_current_thread_slot, thread);
    set_thread_data((void *)(thread->pthread + g_thread_data_offset));
    uint64_t regs[8];
    wait_for_work(thread, 0, regs);
    set_thread_data((void *)(thread->pthread + g_thread_data_offset));
    switch_to_mac_stack(thread);
    enter_mac(regs, &thread->host_rsp);
    return 0;
}

static void start_worker(void) {
    MacThread *thread = create_thread_record();
    int err;
    uint64_t pthread_size = (g_pthread_size + GUEST_PAGE - 1) & ~(GUEST_PAGE - 1);
    uint64_t base = vm_map(0, GUEST_PAGE + WQ_STACK + pthread_size, 3, 0, 0, 0, &err);
    if (!base) {
        stop_with_error("no memory for a work queue thread");
    }
    vm_protect(base, GUEST_PAGE, 0);
    thread->kind = 2;
    thread->stack_lo = base + GUEST_PAGE;
    thread->pthread = base + GUEST_PAGE + WQ_STACK;
    vm_touch(thread->stack_lo, WQ_STACK + pthread_size, 1);
    *(uint32_t *)(thread->pthread + g_thread_data_offset + g_thread_port_offset) = thread->port;
    HANDLE handle = CreateThread(NULL, HOST_STACK, worker_thread, thread, STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
    if (!handle) {
        stop_with_error("cannot create a work queue thread (%lu)", GetLastError());
    }
    CloseHandle(handle);
}

static void wake_workers(void) {
    AcquireSRWLockExclusive(&g_work_lock);
    int need = count_pending_work() - g_idle_workers, spawn_n = 0;
    while (spawn_n < need && g_worker_count < 256) {
        g_worker_count++;
        spawn_n++;
    }
    ReleaseSRWLockExclusive(&g_work_lock);
    WakeAllConditionVariable(&g_work_wake);
    while (spawn_n-- > 0) {
        start_worker();
    }
}

static DWORD WINAPI wake_workers_thread(LPVOID context) {
    (void)context;
    wake_workers();
    return 0;
}

void request_event_worker(int bucket) {
    AcquireSRWLockExclusive(&g_work_lock);
    g_event_requests[bucket] = 1;
    int idle = g_idle_workers;
    ReleaseSRWLockExclusive(&g_work_lock);
    if (idle) {
        WakeAllConditionVariable(&g_work_wake);
    } else {
        QueueUserWorkItem(wake_workers_thread, NULL, WT_EXECUTEDEFAULT);
    }
}

void request_workloop_worker(void *queue_handle, int qos) {
    AcquireSRWLockExclusive(&g_work_lock);
    if (g_waiting_workloop_count == 4096) {
        stop_with_error("too many pending workloops");
    }
    g_waiting_workloops[g_waiting_workloop_count].kq = queue_handle;
    g_waiting_workloops[g_waiting_workloop_count++].qos = qos;
    int idle = g_idle_workers;
    ReleaseSRWLockExclusive(&g_work_lock);
    if (idle) {
        WakeAllConditionVariable(&g_work_wake);
    } else {
        QueueUserWorkItem(wake_workers_thread, NULL, WT_EXECUTEDEFAULT);
    }
}

int64_t sys_workq_kernreturn(SyscallArgs *args) {
    int operation = (int)args->a[0];
    switch (operation) {
        case 0x10:
        case 0x80:
        case 0x200:
        case 0x400:
            return 0;
        case 0x20: {
            int qos = qos_from_priority(args->a[3]), overcommit = (args->a[3] & 0x80000000u) != 0,
                count = (int)args->a[2];
            AcquireSRWLockExclusive(&g_work_lock);
            g_requests[qos][overcommit] += count;
            ReleaseSRWLockExclusive(&g_work_lock);
            wake_workers();
            return 0;
        }
        case 0x4:
        case 0x40:
        case 0x100: {
            MacThread *thread = current_thread();
            if (operation != 0x4 && (int)args->a[2] > 0) {
                kqueue_return_changes(operation == 0x100 ? thread->workloop : NULL, args->a[1], (int)args->a[2]);
            }
            if (thread->bucket) {
                AcquireSRWLockExclusive(&g_work_lock);
                g_event_busy[thread->bucket] = 0;
                g_event_requests[thread->bucket] = 1;
                thread->bucket = 0;
                ReleaseSRWLockExclusive(&g_work_lock);
            }
            uint64_t registers_out[8];
            wait_for_work(thread, FLAG_REUSE, registers_out);
            CONTEXT *registers = args->context;
            registers->Rip = registers_out[0];
            registers->Rsp = registers_out[1];
            registers->Rdi = registers_out[2];
            registers->Rsi = registers_out[3];
            registers->Rdx = registers_out[4];
            registers->Rcx = registers_out[5];
            registers->R8 = registers_out[6];
            registers->R9 = registers_out[7];
            set_thread_data((void *)(thread->pthread + g_thread_data_offset));
            args->registers_replaced = 1;
            return 0;
        }
    }
    LOG_WARNING("workq_kernreturn op %#x unimplemented", operation);
    return -MAC_EINVAL;
}

#define ULF_NO_ERRNO 0x01000000

static int64_t ulock_result(uint32_t operation, int error) {
    return (operation & ULF_NO_ERRNO) ? (int64_t)(uint32_t)-error : -error;
}

int64_t sys_ulock_wait(SyscallArgs *args, int is_version_2) {
    uint32_t operation = (uint32_t)args->a[0], kind = operation & 0xFF;
    size_t size = kind == 5 || kind == 6 ? 8 : 4;
    uint64_t value = args->a[2], timeout = args->a[3];
    if (!is_version_2) {
        timeout &= 0xFFFFFFFF;
    }
    uint64_t nanoseconds = is_version_2 ? (timeout > 1000000000000000000ull ? 0 : timeout) : timeout * 1000;
    if (!args->a[1] || (args->a[1] & (size - 1))) {
        return ulock_result(operation, MAC_EINVAL);
    }

    static volatile LONG waiters[4096];
    volatile LONG *w = &waiters[(args->a[1] >> 2) * 0x9E3779B1u >> 20 & 4095];
    InterlockedIncrement(w);
    int error = wait_on_address((void *)args->a[1], &value, size, nanoseconds);
    LONG left = InterlockedDecrement(w);
    if (error) {
        return ulock_result(operation, error > 0 ? MAC_ETIMEDOUT : MAC_EFAULT);
    }
    return left;
}

int64_t sys_ulock_wake(SyscallArgs *args) {
    if (args->a[0] & 0x100) {
        WakeByAddressAll((void *)args->a[1]);
    } else {
        WakeByAddressSingle((void *)args->a[1]);
    }
    return 0;
}

#define SEQ_INC 0x100u
#define SEQ_MASK 0xFFFFFF00u

typedef struct Waiter {
    struct Waiter *next;
    uint32_t sequence;
    int woken;
    CONDITION_VARIABLE wake;
} Waiter;

typedef struct WaitQueue {
    struct WaitQueue *next;
    uint64_t address;
    Waiter *waiters;
    uint32_t pre_post_sequence;
    int pre_post;
} WaitQueue;

static WaitQueue *g_wait_queues[1024];
static SRWLOCK g_wait_queue_lock = SRWLOCK_INIT;

static WaitQueue *get_wait_queue(uint64_t addr, int create) {
    WaitQueue **link = &g_wait_queues[(addr >> 4) % 1024];
    for (WaitQueue *queue = *link; queue; queue = queue->next) {
        if (queue->address == addr) {
            return queue;
        }
    }
    if (!create) {
        return NULL;
    }
    WaitQueue *queue = allocate(1, sizeof *queue);
    queue->address = addr;
    queue->next = *link;
    *link = queue;
    return queue;
}

static void free_wait_queue_if_empty(WaitQueue *queue) {
    if (queue->waiters || queue->pre_post) {
        return;
    }
    for (WaitQueue **link = &g_wait_queues[(queue->address >> 4) % 1024]; *link; link = &(*link)->next) {
        if (*link == queue) {
            *link = queue->next;
            free(queue);
            return;
        }
    }
}

static int sequence_before(uint32_t first, uint32_t second) {
    return (int32_t)((first & SEQ_MASK) - (second & SEQ_MASK)) <= 0;
}

static int wake_waiter(WaitQueue *queue, uint32_t upto, int max) {
    int count = 0;
    for (Waiter **link = &queue->waiters; *link && count < max;) {
        Waiter *waiter = *link;
        if (!sequence_before(waiter->sequence, upto)) {
            link = &waiter->next;
            continue;
        }
        *link = waiter->next;
        waiter->woken = 1;
        count++;
        WakeConditionVariable(&waiter->wake);
    }
    return count;
}

int64_t sys_psynch(int number, SyscallArgs *args) {
    uint64_t *address_inout = args->a;
    switch (number) {
        case 305: {
            uint32_t sequence = (uint32_t)address_inout[1] & SEQ_MASK;
            int64_t result = 0;
            if (address_inout[3]) {
                LOG_WARNING("psynch_cvwait with a kernel mutex (%#llx)", TO_ULL(address_inout[3]));
            }
            AcquireSRWLockExclusive(&g_wait_queue_lock);
            WaitQueue *queue = get_wait_queue(address_inout[0], 1);
            if (queue->pre_post && sequence_before(sequence, queue->pre_post_sequence)) {
                queue->pre_post--;
                free_wait_queue_if_empty(queue);
                ReleaseSRWLockExclusive(&g_wait_queue_lock);
                return SEQ_INC;
            }
            Waiter waiter = {NULL, sequence, 0, CONDITION_VARIABLE_INIT};
            Waiter **link = &queue->waiters;
            while (*link) {
                link = &(*link)->next;
            }
            *link = &waiter;
            uint64_t nanoseconds = address_inout[6] * 1000000000ull + (address_inout[7] & 0xFFFFFFFF);
            uint64_t end = nanoseconds && nanoseconds < 1000000000000000000ull ? mach_time_now() + nanoseconds : 0;
            while (!waiter.woken) {
                if (end && mach_time_now() >= end) {
                    break;
                }
                wait_until(&waiter.wake, &g_wait_queue_lock, end);
            }
            if (!waiter.woken) {
                for (link = &queue->waiters; *link; link = &(*link)->next) {
                    if (*link == &waiter) {
                        *link = waiter.next;
                        break;
                    }
                }
                result = -MAC_ETIMEDOUT;
            }
            free_wait_queue_if_empty(queue);
            ReleaseSRWLockExclusive(&g_wait_queue_lock);
            return result;
        }
        case 304:
        case 303: {
            uint32_t upto = (uint32_t)address_inout[1] & SEQ_MASK;
            int want = number == 304 ? 1 : (int)(((uint32_t)address_inout[2] & SEQ_MASK) / SEQ_INC);
            AcquireSRWLockExclusive(&g_wait_queue_lock);
            WaitQueue *queue = get_wait_queue(address_inout[0], 1);
            int k = wake_waiter(queue, upto, want);
            if (k < want) {
                queue->pre_post += want - k;
                queue->pre_post_sequence = upto;
            }
            free_wait_queue_if_empty(queue);
            ReleaseSRWLockExclusive(&g_wait_queue_lock);
            return (int64_t)k * SEQ_INC;
        }

        case 301: {
            if ((address_inout[4] & 0x1C0) == 0x40) {
                LOG_WARNING("psynch: fair-share mutex %#llx treated as first-fit", TO_ULL(address_inout[0]));
            }
            AcquireSRWLockExclusive(&g_wait_queue_lock);
            WaitQueue *queue = get_wait_queue(address_inout[0], 1);
            if (queue->pre_post) {
                queue->pre_post--;
            } else {
                Waiter waiter = {NULL, 0, 0, CONDITION_VARIABLE_INIT};
                Waiter **link = &queue->waiters;
                while (*link) {
                    link = &(*link)->next;
                }
                *link = &waiter;
                while (!waiter.woken) {
                    SleepConditionVariableSRW(&waiter.wake, &g_wait_queue_lock, INFINITE, 0);
                }
            }
            free_wait_queue_if_empty(queue);
            ReleaseSRWLockExclusive(&g_wait_queue_lock);
            return (int64_t)((uint32_t)address_inout[1] & SEQ_MASK) | 0x3;
        }
        case 302: {
            AcquireSRWLockExclusive(&g_wait_queue_lock);
            WaitQueue *queue = get_wait_queue(address_inout[0], 1);
            if (queue->waiters) {
                Waiter *waiter = queue->waiters;
                queue->waiters = waiter->next;
                waiter->woken = 1;
                WakeConditionVariable(&waiter->wake);
            } else {
                queue->pre_post++;
            }
            free_wait_queue_if_empty(queue);
            ReleaseSRWLockExclusive(&g_wait_queue_lock);
            return 0;
        }
        case 312: {
            AcquireSRWLockExclusive(&g_wait_queue_lock);
            WaitQueue *queue = get_wait_queue(address_inout[0], 0);
            if (queue) {
                queue->pre_post = 0;
                free_wait_queue_if_empty(queue);
            }
            ReleaseSRWLockExclusive(&g_wait_queue_lock);
            return 0;
        }
    }
    static uint8_t warned[32];
    if (!warned[number & 31]) {
        warned[number & 31] = 1;
        char text[256];
        LOG_WARNING("psynch syscall %d unimplemented, from %s", number,
                    describe_address(*(uint64_t *)args->context->Rsp, text, sizeof text));
    }
    return -MAC_EINVAL;
}

_Noreturn void run_main_thread(uint64_t rip, uint64_t rsp, uint64_t argument0, uint64_t argument1, uint64_t argument2,
                               uint64_t argument3) {
    MacThread *thread = current_thread();
    uint64_t regs[8] = {rip, rsp, argument0, argument1, argument2, argument3, 0, 0};
    switch_to_mac_stack(thread);
    enter_mac(regs, &thread->host_rsp);
    stop_with_error("macOS entry point returned");
}
