#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#include "kernel.h"
#include "functions.h"
#include "app.h"

static DWORD g_thread_data_slot = TLS_OUT_OF_INDEXES;
int g_process_id;
static volatile LONG g_is_crashing;

static inline uint64_t read_fs_base(void) {
    uint64_t value;
    __asm__ volatile("rdfsbase %0" : "=r"(value));
    return value;
}

static inline void write_fs_base(uint64_t value) {
    __asm__ volatile("wrfsbase %0" ::"r"(value));
}

void *get_thread_data(void) {
    return TlsGetValue(g_thread_data_slot);
}

void set_thread_data(void *base) {
    TlsSetValue(g_thread_data_slot, base);
    write_fs_base((uint64_t)base);
}

static int has_fs_prefix(const uint8_t *instruction) {
    for (int i = 0; i < 15; i++) {
        uint8_t prefix = instruction[i];
        if (prefix == 0x64) {
            return 1;
        }
        if (prefix == 0x65 || prefix == 0x66 || prefix == 0x67 || prefix == 0xF0 || prefix == 0xF2 || prefix == 0xF3 ||
            prefix == 0x2E || prefix == 0x36 || prefix == 0x3E || prefix == 0x26) {
            continue;
        }
        return 0;
    }
    return 0;
}

int is_mac_code(uint64_t rip) {
    return cache_contains((void *)rip) || vm_is_mac_memory(rip) || rip < 0x10000 || find_image_at((void *)rip) != NULL;
}

static const char *syscall_class_name(uint64_t rax) {
    switch (rax >> 24) {
        case 1:
            return "mach";
        case 2:
            return "unix";
        case 3:
            return "machdep";
        case 4:
            return "diag";
    }
    return "?";
}

volatile LONG64 g_thread_data_repairs, g_page_faults, g_bsd_call_counts[600], g_mach_call_counts[128];
static uint64_t g_syscall_count;
static __thread char g_last_call[160] = "(nothing)";

static int g_traced_syscall = -1;

void print_stack(uint64_t rip, uint64_t frame_pointer, int max) {
    char text[512];
    LOG_ERROR("  at %s", describe_address(rip, text, sizeof text));
    for (int i = 0; i < max && frame_pointer && !(frame_pointer & 7) && vm_is_mapped(frame_pointer); i++) {
        uint64_t result = ((uint64_t *)frame_pointer)[1], caller_frame = ((uint64_t *)frame_pointer)[0];
        if (!result) {
            break;
        }
        LOG_ERROR("     %s", describe_address(result, text, sizeof text));
        if (caller_frame <= frame_pointer) {
            break;
        }
        frame_pointer = caller_frame;
    }
}

static void dispatch_syscall(CONTEXT *registers) {
    SyscallArgs args;
    memset(&args, 0, sizeof args);
    args.context = registers;
    args.a[0] = registers->Rdi;
    args.a[1] = registers->Rsi;
    args.a[2] = registers->Rdx;
    args.a[3] = registers->R10;
    args.a[4] = registers->R8;
    args.a[5] = registers->R9;
    uint64_t *stack_words = (uint64_t *)registers->Rsp;
    for (int i = 6; i < 10; i++) {
        args.a[i] = stack_words[i - 5];
    }
    uint64_t rax = registers->Rax, call_class = rax >> 24;
    int count = (int)(rax & 0xFFFFFF);
    uint64_t next = registers->Rip + 2;
    InterlockedIncrement64((LONG64 *)&g_syscall_count);
    if (g_log_level >= LEVEL_TRACE) {
        snprintf(g_last_call, sizeof g_last_call, "class %llu call %d (%#llx, %#llx, %#llx, %#llx)",
                 (unsigned long long)call_class, count, (unsigned long long)args.a[0], (unsigned long long)args.a[1],
                 (unsigned long long)args.a[2], (unsigned long long)args.a[3]);
    }
    MacThread *self = current_thread();
    int previous_class = self->call_class, previous_number = self->call_number;
    self->call_rip = *(uint64_t *)registers->Rsp;
    self->call_rbp = registers->Rbp;
    self->call_number = count;
    self->call_class = (int)call_class;
    if (call_class == 2 && count < 600) {
        g_bsd_call_counts[count]++;
    } else if (call_class == 1 && count < 128) {
        g_mach_call_counts[count]++;
    }
    if (call_class == 2) {
        if (count == g_traced_syscall) {
            print_stack(*(uint64_t *)registers->Rsp, registers->Rbp, 24);
        }
        int64_t value = handle_bsd_syscall(count, &args);
        self->call_class = previous_class;
        self->call_number = previous_number;
        if (args.registers_replaced) {
            return;
        }
        if (value < 0 && value > -4096) {
            registers->Rax = (uint64_t)(-value);
            registers->EFlags |= 1;
        } else {
            registers->Rax = (uint64_t)value;
            registers->Rdx = args.second_result;
            registers->EFlags &= ~1u;
        }
    } else if (call_class == 1) {
        registers->Rax = handle_mach_trap(count, &args);
        self->call_class = previous_class;
        self->call_number = previous_number;
    } else if (call_class == 3) {
        self->call_class = previous_class;
        if (count == 3) {
            set_thread_data((void *)args.a[0]);
            registers->Rax = 0;
        } else {
            LOG_WARNING("machdep syscall %d unimplemented", count);
            registers->Rax = (uint64_t)MAC_ENOSYS;
            registers->EFlags |= 1;
        }
    } else {
        LOG_WARNING("syscall class %s (%#llx) unimplemented", syscall_class_name(rax), (unsigned long long)rax);
        registers->Rax = (uint64_t)MAC_ENOSYS;
        registers->EFlags |= 1;
    }
    registers->Rcx = next;
    registers->R11 = registers->EFlags;
    registers->Rip = next;
}

static void clear_high_zmm(CONTEXT *registers) {
    DWORD64 features;
    if (GetXStateFeaturesMask(registers, &features) && (features & (1ull << 7))) {
        SetXStateFeaturesMask(registers, features & ~(1ull << 7));
    }
}

static void handle_syscall(CONTEXT *registers) {
    MacThread *thread = current_thread();
    CONTEXT *prev = thread->context;
    thread->context = registers;
    dispatch_syscall(registers);
    clear_high_zmm(registers);
    MemoryBarrier();
    if (thread->suspend_requested && !thread->call_class) {
        park_thread(thread);
    }
    thread->context = prev;
}

static LONG WINAPI handle_unhandled_exception(EXCEPTION_POINTERS *exception) {
    uint64_t rip = (uint64_t)exception->ExceptionRecord->ExceptionAddress;
    HMODULE module = NULL;
    char path[MAX_PATH] = "?";
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCSTR)rip, &module);
    if (module) {
        GetModuleFileNameA(module, path, sizeof path);
    }
    LOG_ERROR("unhandled exception %#lx in %s+%#llx, address %#llx", exception->ExceptionRecord->ExceptionCode, path,
              (unsigned long long)(rip - (uint64_t)module),
              (unsigned long long)exception->ExceptionRecord->ExceptionInformation[1]);
    ExitProcess(139);
}

void run_fault_test(int kind) {
    LOG_INFO("fault test %d", kind);
    if (kind & 1) {
        OutputDebugStringA("macload test line\n");
    }
    if (kind & 2) {
        LOG_INFO("bad address probe says %d", IsBadReadPtr((void *)0x10, 8));
    }
    if (kind & 4) {
        uint8_t *memory_block = VirtualAlloc(NULL, 0x200000, MEM_RESERVE, PAGE_READWRITE);
        VirtualAlloc(memory_block + 0x80000, 0x40000, MEM_COMMIT, PAGE_READWRITE);
        for (int i = 0; i < 2; i++) {
            if (i) {
                memory_block = VirtualAlloc((void *)0x7D0000000000, 0x200000, MEM_RESERVE, PAGE_READWRITE);
                if (!memory_block) {
                    break;
                }
                VirtualAlloc(memory_block + 0x80000, 0x40000, MEM_COMMIT, PAGE_READWRITE);
            }
            uint64_t stack_pointer = (uint64_t)memory_block + 0xC0000 - 64;
            __asm__ volatile("movq %%rsp, %%rbx\n movq %0, %%rsp\n movl $3, %%ecx\n call *%1\n movq %%rbx, %%rsp"
                             :
                             : "r"(stack_pointer), "r"(run_fault_test)
                             : "rbx", "rax", "rcx", "rdx", "r8", "r9", "r10", "r11", "xmm0", "xmm1", "xmm2", "xmm3",
                               "xmm4", "xmm5", "memory", "cc");
            LOG_INFO("other stack %d fine", i);
        }
    }
    LOG_INFO("fault test survived");
}

static LONG CALLBACK handle_exception(EXCEPTION_POINTERS *exception) {
    EXCEPTION_RECORD *record = exception->ExceptionRecord;
    CONTEXT *registers = exception->ContextRecord;
    uint64_t rip = registers->Rip;
    switch (record->ExceptionCode) {
        case 0x40010006:
        case 0x4001000A: {
            static LONG value;
            if (record->ExceptionCode == 0x40010006 && record->NumberParameters >= 2 &&
                InterlockedIncrement(&value) <= 20) {
                LOG_INFO("windows says: %.200s", (const char *)record->ExceptionInformation[1]);
            }
        }
            return EXCEPTION_CONTINUE_EXECUTION;
        case EXCEPTION_ACCESS_VIOLATION: {
            if (load_cache_piece(record->ExceptionInformation[1])) {
                clear_high_zmm(registers);
                return EXCEPTION_CONTINUE_EXECUTION;
            }
        }
            if (record->ExceptionInformation[0] != 8 &&
                vm_fault(record->ExceptionInformation[1], record->ExceptionInformation[0] == 1)) {
                g_page_faults++;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (record->ExceptionInformation[0] != 8 && has_fs_prefix((const uint8_t *)rip)) {
                void *base = TlsGetValue(g_thread_data_slot);
                if (!base) {
                    base = VirtualAlloc(0, 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
                    base = (uint8_t *)base + 0x8000;
                    TlsSetValue(g_thread_data_slot, base);
                }
                if (read_fs_base() != (uint64_t)base) {
                    write_fs_base((uint64_t)base);
                    g_thread_data_repairs++;
                    clear_high_zmm(registers);
                    return EXCEPTION_CONTINUE_EXECUTION;
                }
            }
            break;
        case EXCEPTION_BREAKPOINT:
            if (handle_trace_point((uint64_t)record->ExceptionAddress, registers)) {
                registers->Rip = (uint64_t)record->ExceptionAddress;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            break;
        case EXCEPTION_ILLEGAL_INSTRUCTION:
            if (((uint8_t *)rip)[0] == 0x0F && ((uint8_t *)rip)[1] == 0x0B &&
                (is_cache_syscall(rip) || is_app_syscall(rip))) {
                handle_syscall(registers);
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            break;
    }
    if (is_mac_code(rip) && record->ExceptionCode != 0x406D1388) {
        char why[128];
        snprintf(why, sizeof why, "exception %#lx%s", record->ExceptionCode,
                 record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION      ? " (access violation)"
                 : record->ExceptionCode == EXCEPTION_ILLEGAL_INSTRUCTION ? " (ud2 / __builtin_trap)"
                 : record->ExceptionCode == EXCEPTION_BREAKPOINT          ? " (int3)"
                                                                          : "");
        if (record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
            snprintf(why + strlen(why), sizeof why - strlen(why), " %s %#llx",
                     record->ExceptionInformation[0] ? "writing" : "reading",
                     (unsigned long long)record->ExceptionInformation[1]);
        }
        report_crash(why, registers);
        if (record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
            vm_describe(record->ExceptionInformation[1]);
        }
        ExitProcess(134);
    }
    if (record->ExceptionCode != EXCEPTION_ACCESS_VIOLATION && record->ExceptionCode != 0x406D1388) {
        static LONG value;
        char text[256];
        if (InterlockedIncrement(&value) <= 20) {
            LOG_INFO("windows exception %#lx at %s", record->ExceptionCode, describe_address(rip, text, sizeof text));
        }
    }

    if (record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
        HMODULE module = NULL, own_module = GetModuleHandleA(NULL);
        GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)rip, &module);
        if (module && module != own_module) {
            static LONG value;
            if (InterlockedIncrement(&value) <= 5) {
                char path[MAX_PATH];
                GetModuleFileNameA(module, path, sizeof path);
                LOG_INFO("a fault in %s+%#llx (%s %#llx) is left to it", strrchr(path, '\\') + 1,
                         (unsigned long long)(rip - (uint64_t)module),
                         record->ExceptionInformation[0] ? "writing" : "reading",
                         (unsigned long long)record->ExceptionInformation[1]);
            }
            return EXCEPTION_CONTINUE_SEARCH;
        }
    }
    if (record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
        HMODULE own_module = GetModuleHandleA(NULL);
        if (!InterlockedExchange(&g_is_crashing, 1)) {
            LOG_ERROR("loader fault at macload+%#llx %s %#llx while serving: %s",
                      (unsigned long long)(rip - (uint64_t)own_module),
                      record->ExceptionInformation[0] ? "writing" : "reading",
                      (unsigned long long)record->ExceptionInformation[1], g_last_call);
        }
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

static void print_crash_info(uint64_t rip) {
    MacImage *image = find_image_at((void *)rip);
    if (!image) {
        return;
    }
    mach_header_64 *mach_header = (mach_header_64 *)image->header;
    uint8_t *bytes = (uint8_t *)(mach_header + 1);
    for (uint32_t i = 0; i < mach_header->ncmds; i++) {
        segment_command_64 *segment = (segment_command_64 *)bytes;
        section_64 *section = (section_64 *)(segment + 1);
        if (segment->cmd == LC_SEGMENT_64) {
            for (uint32_t k = 0; k < segment->nsects; k++) {
                if (!strncmp(section[k].sectname, "__crash_info", 16)) {
                    uint64_t *crash_info = (uint64_t *)(section[k].addr + image->offset);

                    if (crash_info[1] && vm_is_mapped(crash_info[1])) {
                        LOG_ERROR("reason: %.400s", (char *)crash_info[1]);
                    }
                    if (crash_info[4] && vm_is_mapped(crash_info[4])) {
                        LOG_ERROR("reason: %.400s", (char *)crash_info[4]);
                    }
                    if (section[k].size >= 64 && crash_info[7]) {
                        LOG_ERROR("abort cause: %lld (%#llx)", (long long)crash_info[7],
                                  (unsigned long long)crash_info[7]);
                    }
                }
            }
        }
        bytes += segment->cmdsize;
    }
}

void report_crash(const char *why, CONTEXT *registers) {
    if (InterlockedExchange(&g_is_crashing, 1)) {
        Sleep(INFINITE);
    }
    char text[512];
    LOG_ERROR("==== macOS process crashed: %s ====", why);
    LOG_ERROR("rip %s", describe_address(registers->Rip, text, sizeof text));
    print_crash_info(registers->Rip);
    LOG_ERROR("rax=%016llx rbx=%016llx rcx=%016llx rdx=%016llx", (unsigned long long)registers->Rax,
              (unsigned long long)registers->Rbx, (unsigned long long)registers->Rcx,
              (unsigned long long)registers->Rdx);
    LOG_ERROR("rsi=%016llx rdi=%016llx rbp=%016llx rsp=%016llx", (unsigned long long)registers->Rsi,
              (unsigned long long)registers->Rdi, (unsigned long long)registers->Rbp,
              (unsigned long long)registers->Rsp);
    LOG_ERROR("r8 =%016llx r9 =%016llx r10=%016llx r11=%016llx", (unsigned long long)registers->R8,
              (unsigned long long)registers->R9, (unsigned long long)registers->R10,
              (unsigned long long)registers->R11);
    LOG_ERROR("r12=%016llx r13=%016llx r14=%016llx r15=%016llx", (unsigned long long)registers->R12,
              (unsigned long long)registers->R13, (unsigned long long)registers->R14,
              (unsigned long long)registers->R15);
    uint8_t *instruction = (uint8_t *)registers->Rip;
    if (vm_is_mapped((uint64_t)instruction) || cache_contains(instruction)) {
        LOG_ERROR("code: %02x %02x %02x %02x %02x %02x %02x %02x", instruction[0], instruction[1], instruction[2],
                  instruction[3], instruction[4], instruction[5], instruction[6], instruction[7]);
    }
    if (vm_is_mapped(registers->Rsp - 0x100) && vm_is_mapped(registers->Rsp + 0x40)) {
        for (int text_length = -0x100; text_length < 0x40; text_length += 0x20) {
            uint64_t *stack_words = (uint64_t *)(registers->Rsp + text_length);
            LOG_ERROR("  rsp%+04x: %016llx %016llx %016llx %016llx", text_length, (unsigned long long)stack_words[0],
                      (unsigned long long)stack_words[1], (unsigned long long)stack_words[2],
                      (unsigned long long)stack_words[3]);
        }
    }
    uint64_t frame_pointer = registers->Rbp;
    for (int i = 0; i < 48 && frame_pointer; i++) {
        MEMORY_BASIC_INFORMATION region_info;
        if (!VirtualQuery((void *)frame_pointer, &region_info, sizeof region_info) || region_info.State != MEM_COMMIT ||
            (frame_pointer & 7)) {
            break;
        }
        uint64_t result = ((uint64_t *)frame_pointer)[1];
        if (!result) {
            break;
        }
        LOG_ERROR("  #%02d %s", i, describe_address(result, text, sizeof text));
        uint64_t next_frame = ((uint64_t *)frame_pointer)[0];
        if (next_frame <= frame_pointer) {
            break;
        }
        frame_pointer = next_frame;
    }
}

extern uint64_t g_dyld_image_infos;
extern volatile LONG g_frame_was_shown;

static DWORD WINAPI log_loaded_images(LPVOID context) {
    static char seen[4096];
    (void)context;
    for (;; Sleep(1000)) {
        if (!g_dyld_image_infos) {
            continue;
        }
        uint32_t count = *(uint32_t *)(g_dyld_image_infos + 4);
        uint64_t images = *(uint64_t *)(g_dyld_image_infos + 8);
        if (!images || !vm_is_mapped(images)) {
            continue;
        }
        FILE *file = NULL;
        for (uint32_t i = 0; i < count; i++) {
            uint64_t path = *(uint64_t *)(images + i * 24 + 8);
            if (!path || !vm_is_mapped(path)) {
                continue;
            }
            MacImage *image = cache_image_by_path((char *)path);
            if (!image || image->cache_index >= 4096 || seen[image->cache_index]) {
                continue;
            }
            seen[image->cache_index] = 1;
            if (!file) {
                file = fopen(getenv("ROBLOX_LIST_LIBRARIES"), "a");
            }
            if (file) {
                fprintf(file, "%s\n", (char *)path);
            }
        }
        if (file) {
            fclose(file);
        }
    }
    return 0;
}

static DWORD WINAPI loading_libraries_thread(LPVOID context) {
    uint32_t reported = 0;
    (void)context;
    for (int i = 0; i < 6000 && !g_frame_was_shown; i++, Sleep(10)) {
        if (!g_dyld_image_infos) {
            continue;
        }
        uint32_t count = *(uint32_t *)(g_dyld_image_infos + 4);
        uint64_t images = *(uint64_t *)(g_dyld_image_infos + 8);
        if (count <= reported || !images || !vm_is_mapped(images)) {
            continue;
        }
        uint64_t path = *(uint64_t *)(images + (count - 1) * 24 + 8);
        if (path && vm_is_mapped(path)) {
            report_loading_file((const char *)path);
            reported = count;
        }
    }
    return 0;
}

void report_speed(double fps, double worst_ms) {
    static LONG64 last_bsd[600], last_mach[128], last_repairs, last_faults;
    static uint64_t started;
    uint64_t now = GetTickCount64();
    double seconds = started ? (now - started) / 1000.0 : 1;
    started = now;
    char text[700];
    int text_length =
        snprintf(text, sizeof text,
                 "speed: %.0f fps (slowest frame %.0f ms), per second: %.0f tsd repairs, %.0f page faults; calls:", fps,
                 worst_ms, (g_thread_data_repairs - last_repairs) / seconds, (g_page_faults - last_faults) / seconds);
    last_repairs = g_thread_data_repairs;
    last_faults = g_page_faults;
    for (int top = 0; top < 9; top++) {
        LONG64 best = 0;
        int best_index = 0;
        for (int i = 0; i < 728; i++) {
            LONG64 difference =
                i < 600 ? g_bsd_call_counts[i] - last_bsd[i] : g_mach_call_counts[i - 600] - last_mach[i - 600];
            if (difference > best) {
                best = difference;
                best_index = i;
            }
        }
        if (!best) {
            break;
        }
        text_length +=
            snprintf(text + text_length, sizeof text - text_length, " %s%d=%.0f", best_index < 600 ? "bsd" : "mach",
                     best_index < 600 ? best_index : best_index - 600, best / seconds);
        if (best_index < 600) {
            last_bsd[best_index] = g_bsd_call_counts[best_index];
        } else {
            last_mach[best_index - 600] = g_mach_call_counts[best_index - 600];
        }
    }
    for (int i = 0; i < 600; i++) {
        last_bsd[i] = g_bsd_call_counts[i];
    }
    for (int i = 0; i < 128; i++) {
        last_mach[i] = g_mach_call_counts[i];
    }
    LOG_INFO("%s", text);
    log_input_state();
}

static DWORD WINAPI watchdog_thread(LPVOID context) {
    Sleep((DWORD)(uintptr_t)context);
    dump_all_threads();
    return 0;
}

void start_kernel(void) {
    g_thread_data_slot = TlsAlloc();
    {
        char text[16];
        if (GetEnvironmentVariableA("ROBLOX_TRACE_SYSCALL", text, sizeof text)) {
            g_traced_syscall = atoi(text);
        }
    }
    g_process_id = (int)GetCurrentProcessId();
    AddVectoredExceptionHandler(1, handle_exception);
    SetUnhandledExceptionFilter(handle_unhandled_exception);
    if (getenv("ROBLOX_RUN_ID")) {
        CloseHandle(CreateThread(0, 0, loading_libraries_thread, 0, 0, 0));
    }
    if (getenv("ROBLOX_LIST_LIBRARIES")) {
        CloseHandle(CreateThread(0, 0, log_loaded_images, 0, 0, 0));
    }
    char text[16];
    if (GetEnvironmentVariableA("ROBLOX_DUMP_THREADS_AFTER", text, sizeof text)) {
        CloseHandle(CreateThread(0, 0, watchdog_thread, (void *)(uintptr_t)(atoi(text) * 1000), 0, 0));
    }
}
