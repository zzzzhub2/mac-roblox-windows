#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#include "kernel.h"
#include "functions.h"
#include <mmsystem.h>
typedef LONG(NTAPI *ConditionWaitFunction)(PVOID, PVOID, PLARGE_INTEGER, ULONG);
typedef LONG(NTAPI *AddressWaitFunction)(volatile void *, void *, SIZE_T, PLARGE_INTEGER);
static ConditionWaitFunction nt_wait_alert;
static AddressWaitFunction nt_wait_on_address;

void start_timing(void) {
    HMODULE module = GetModuleHandleW(L"ntdll.dll");
    nt_wait_alert = (ConditionWaitFunction)(void *)GetProcAddress(module, "RtlSleepConditionVariableSRW");
    nt_wait_on_address = (AddressWaitFunction)(void *)GetProcAddress(module, "RtlWaitOnAddress");
    PROCESS_POWER_THROTTLING_STATE throttling = {PROCESS_POWER_THROTTLING_CURRENT_VERSION, 0x1 | 0x4, 0};
    SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &throttling, sizeof throttling);
    timeBeginPeriod(1);
    LONG(NTAPI * set_timer_resolution)(ULONG, BOOLEAN, PULONG) = (void *)GetProcAddress(module, "NtSetTimerResolution");
    ULONG current = 0;
    if (set_timer_resolution) {
        set_timer_resolution(5000, TRUE, &current);
    }
    LOG_INFO("timing: clock tick %.2f ms", current / 10000.0);
}

void wait_until(CONDITION_VARIABLE *condition, SRWLOCK *lock, uint64_t deadline) {
    if (!deadline || deadline == ~0ull) {
        SleepConditionVariableSRW(condition, lock, INFINITE, 0);
        return;
    }
    uint64_t now = mach_time_now();
    if (now >= deadline) {
        return;
    }
    LARGE_INTEGER counter = {.QuadPart = -(LONGLONG)((deadline - now + 99) / 100)};
    nt_wait_alert(condition, lock, &counter, 0);
}

int wait_on_address(volatile void *address, void *expected, size_t size, uint64_t nanoseconds) {
    LARGE_INTEGER counter = {.QuadPart = -(LONGLONG)((nanoseconds + 99) / 100)};
    LONG value = nt_wait_on_address(address, expected, size, nanoseconds ? &counter : NULL);
    return value == 0x102 ? 1 : value < 0 ? -1 : 0;
}

void sleep_until(uint64_t deadline) {
    static __thread HANDLE handle;
    if (!handle) {
        handle = CreateWaitableTimerExW(NULL, NULL, 0x2, TIMER_ALL_ACCESS);
    }
    for (uint64_t now; (now = mach_time_now()) < deadline;) {
        uint64_t delay = deadline - now;
        if (delay > 700000 && handle) {
            LARGE_INTEGER counter = {.QuadPart = -(LONGLONG)((delay - 500000) / 100)};
            SetWaitableTimer(handle, &counter, 0, NULL, NULL, FALSE);
            WaitForSingleObject(handle, INFINITE);
        } else if (delay > 2000000) {
            Sleep((DWORD)(delay / 1000000 - 1));
        } else {
            SwitchToThread();
        }
    }
}
