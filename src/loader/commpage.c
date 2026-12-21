#include "common.h"
#include "functions.h"

#define COMMPAGE 0x7FFFFFE00000ull
static double g_cpu_clock_hz;
static LARGE_INTEGER g_counter_frequency;

uint64_t mach_time_now(void) {
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (uint64_t)((double)counter.QuadPart * 1e9 / (double)g_counter_frequency.QuadPart);
}

static void measure_cpu_clock(void) {
    QueryPerformanceFrequency(&g_counter_frequency);
    LARGE_INTEGER before, after;
    QueryPerformanceCounter(&before);
    uint64_t started = __builtin_ia32_rdtsc();
    do {
        QueryPerformanceCounter(&after);
    } while ((after.QuadPart - before.QuadPart) < g_counter_frequency.QuadPart / 10);
    uint64_t later = __builtin_ia32_rdtsc();
    g_cpu_clock_hz =
        (double)(later - started) * (double)g_counter_frequency.QuadPart / (double)(after.QuadPart - before.QuadPart);
}

static DWORD WINAPI commpage_clock_thread(LPVOID context) {
    volatile uint64_t *time_data = (volatile uint64_t *)((uint8_t *)context + 0xD0);
    for (;; Sleep(250)) {
        FILETIME file_time;
        GetSystemTimePreciseAsFileTime(&file_time);
        uint64_t tick = mach_time_now();
        uint64_t now = (((uint64_t)file_time.dwHighDateTime << 32) | file_time.dwLowDateTime) - 116444736000000000ull,
                 fraction = now % 10000000;
        time_data[0] = 0;
        MemoryBarrier();
        time_data[1] = now / 10000000;
        time_data[2] = (uint64_t)(((unsigned __int128)fraction << 64) / 10000000);
        time_data[3] = 18446744073ull;
        time_data[4] = 1000000000ull;
        MemoryBarrier();
        time_data[0] = tick;
    }
    return 0;
}

void map_commpage(const char *template_path) {
    measure_cpu_clock();
    uint8_t *commpage = VirtualAlloc((void *)COMMPAGE, 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (commpage != (uint8_t *)COMMPAGE) {
        stop_with_error("cannot map the commpage at %#llx (%lu)", COMMPAGE, GetLastError());
    }
    FILE *file = fopen(template_path, "rb");
    if (!file || fread(commpage, 1, 4096, file) != 4096) {
        stop_with_error("cannot read commpage template %s", template_path);
    }
    fclose(file);
    SYSTEM_INFO system_info;
    GetSystemInfo(&system_info);
    MEMORYSTATUSEX memory_status = {sizeof memory_status};
    GlobalMemoryStatusEx(&memory_status);
    uint8_t ncpu = (uint8_t)system_info.dwNumberOfProcessors;
    {
        unsigned cpuid_a, cpuid_b, x, cpuid_d;
        __asm__ volatile("cpuid" : "=a"(cpuid_a), "=b"(cpuid_b), "=c"(x), "=d"(cpuid_d) : "a"(7), "c"(0));
        uint64_t *capabilities = (uint64_t *)(commpage + 0x10);
        *capabilities &= (1ull << 38) - 1;
        if (!(cpuid_b >> 19 & 1)) {
            *capabilities &= ~(1ull << 34);
        }
        if (!(cpuid_b >> 18 & 1)) {
            *capabilities &= ~(1ull << 35);
        }
        if (!(cpuid_b >> 5 & 1) || !(cpuid_b >> 8 & 1) || !IsProcessorFeaturePresent(22)) {
            stop_with_error(
                "this PC's processor is too old: Intel 4th generation (2013) or AMD Ryzen, or newer, is needed");
        }
    }
    commpage[0x22] = ncpu;
    commpage[0x34] = commpage[0x35] = commpage[0x36] = ncpu;
    *(uint64_t *)(commpage + 0x38) = memory_status.ullTotalPhys;

    uint64_t now_ns = mach_time_now();
    *(uint64_t *)(commpage + 0x50) = __builtin_ia32_rdtsc();
    *(uint32_t *)(commpage + 0x58) = (uint32_t)(1e9 * 4294967296.0 / g_cpu_clock_hz);
    *(uint32_t *)(commpage + 0x5C) = 0;
    *(uint64_t *)(commpage + 0x60) = now_ns;
    *(uint32_t *)(commpage + 0x68) = 1;
    *(uint32_t *)(commpage + 0x6C) = 0;
    *(uint64_t *)(commpage + 0x80) = now_ns;
    commpage[0x88] = 0;
    memset(commpage + 0xD0, 0, 40);
    FILETIME file_time;
    GetSystemTimePreciseAsFileTime(&file_time);
    uint64_t unix_us =
        ((((uint64_t)file_time.dwHighDateTime << 32) | file_time.dwLowDateTime) - 116444736000000000ull) / 10;
    *(uint64_t *)(commpage + 0xC8) = unix_us - GetTickCount64() * 1000;
    CloseHandle(CreateThread(NULL, 0x10000, commpage_clock_thread, commpage, STACK_SIZE_PARAM_IS_A_RESERVATION, NULL));
    LOG_INFO("commpage mapped: %u cpus, %llu MB, TSC %.3f GHz", ncpu,
             (unsigned long long)(memory_status.ullTotalPhys >> 20), g_cpu_clock_hz / 1e9);
}
