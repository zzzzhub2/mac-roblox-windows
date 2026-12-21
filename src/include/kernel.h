#pragma once
#include "common.h"
void start_timing(void);
void wait_until(CONDITION_VARIABLE *condition, SRWLOCK *lock, uint64_t deadline);
int wait_on_address(volatile void *address, void *expected, size_t size, uint64_t nanoseconds);
void sleep_until(uint64_t deadline);

enum {
    MAC_EPERM = 1,
    MAC_ENOENT = 2,
    MAC_ESRCH = 3,
    MAC_EINTR = 4,
    MAC_EIO = 5,
    MAC_ENXIO = 6,
    MAC_E2BIG = 7,
    MAC_EBADF = 9,
    MAC_ECHILD = 10,
    MAC_EDEADLK = 11,
    MAC_ENOMEM = 12,
    MAC_EACCES = 13,
    MAC_EFAULT = 14,
    MAC_EBUSY = 16,
    MAC_EEXIST = 17,
    MAC_EXDEV = 18,
    MAC_ENODEV = 19,
    MAC_ENOTDIR = 20,
    MAC_EISDIR = 21,
    MAC_EINVAL = 22,
    MAC_ENFILE = 23,
    MAC_EMFILE = 24,
    MAC_ENOTTY = 25,
    MAC_EFBIG = 27,
    MAC_ENOSPC = 28,
    MAC_ESPIPE = 29,
    MAC_EROFS = 30,
    MAC_EPIPE = 32,
    MAC_ERANGE = 34,
    MAC_EAGAIN = 35,
    MAC_EINPROGRESS = 36,
    MAC_EALREADY = 37,
    MAC_ENOTSOCK = 38,
    MAC_EMSGSIZE = 40,
    MAC_ENOPROTOOPT = 42,
    MAC_EPROTONOSUPPORT = 43,
    MAC_ENOTSUP = 45,
    MAC_EAFNOSUPPORT = 47,
    MAC_EADDRINUSE = 48,
    MAC_EADDRNOTAVAIL = 49,
    MAC_ENETUNREACH = 51,
    MAC_ECONNABORTED = 53,
    MAC_ECONNRESET = 54,
    MAC_ENOBUFS = 55,
    MAC_EISCONN = 56,
    MAC_ENOTCONN = 57,
    MAC_ETIMEDOUT = 60,
    MAC_ECONNREFUSED = 61,
    MAC_ELOOP = 62,
    MAC_ENAMETOOLONG = 63,
    MAC_EHOSTUNREACH = 65,
    MAC_ENOTEMPTY = 66,
    MAC_ENOSYS = 78,
    MAC_EOVERFLOW = 84,
    MAC_ENOATTR = 93,
    MAC_EOWNERDEAD = 105,
};

enum {
    KERN_SUCCESS = 0,
    KERN_INVALID_ADDRESS = 1,
    KERN_PROTECTION_FAILURE = 2,
    KERN_NO_SPACE = 3,
    KERN_INVALID_ARGUMENT = 4,
    KERN_FAILURE = 5,
    KERN_RESOURCE_SHORTAGE = 6,
    KERN_NOT_RECEIVER = 7,
    KERN_NO_ACCESS = 8,
    KERN_INVALID_NAME = 15,
    KERN_INVALID_RIGHT = 17,
    KERN_INVALID_VALUE = 18,
    KERN_UREFS_OVERFLOW = 19,
    KERN_INVALID_CAPABILITY = 20,
    KERN_RIGHT_EXISTS = 21,
    KERN_NOT_SUPPORTED = 46,
    KERN_OPERATION_TIMED_OUT = 49,
    KERN_ABORTED = 14,
    KERN_NAME_EXISTS = 13,
    KERN_NOT_FOUND = 56,
};

#define MACH_MSG_SUCCESS 0
#define MACH_SEND_INVALID_DEST 0x10000003
#define MACH_SEND_TIMED_OUT 0x10000004
#define MACH_SEND_INVALID_RIGHT 0x10000007
#define MACH_SEND_MSG_TOO_SMALL 0x10000008
#define MACH_RCV_INVALID_NAME 0x10004002
#define MACH_RCV_TIMED_OUT 0x10004003
#define MACH_RCV_TOO_LARGE 0x10004004
#define MACH_RCV_INTERRUPTED 0x10004005
#define MACH_RCV_PORT_DIED 0x10004009
#define MACH_RCV_PORT_CHANGED 0x10004006

#define MAC_PROT_READ 1
#define MAC_PROT_WRITE 2
#define MAC_PROT_EXEC 4
#define MAC_MAP_SHARED 0x1
#define MAC_MAP_PRIVATE 0x2
#define MAC_MAP_FIXED 0x10
#define MAC_MAP_ANON 0x1000

#define GUEST_PAGE 0x1000ull
#define GUEST_CPU 0x01000007u
#define HOST_STACK 0x40000

typedef struct {
    uint64_t a[10];
    uint64_t second_result;
    CONTEXT *context;
    int registers_replaced;
} SyscallArgs;

void start_kernel(void);
void *get_thread_data(void);
void set_thread_data(void *base);
void report_crash(const char *why, CONTEXT *registers);
extern int g_process_id;

void start_memory(void);
uint64_t vm_map(uint64_t addr, uint64_t length, int protection, int fixed, int overwrite, uint64_t align, int *err);
int vm_unmap(uint64_t address, uint64_t length);
int vm_protect(uint64_t address, uint64_t length, int protection);
int vm_is_mapped(uint64_t address);
int vm_is_mac_memory(uint64_t address);
void vm_pin(uint64_t address, uint64_t length);
void vm_describe(uint64_t address);
int vm_fault(uint64_t address, int write);
void vm_touch(uint64_t address, uint64_t length, int write);
int vm_region(uint64_t *address_inout, uint64_t *size, int *protection);

int64_t handle_bsd_syscall(int number, SyscallArgs *args);
int fd_read_host(int fd, void *buffer, uint64_t length, int64_t offset);

uint64_t handle_mach_trap(int number, SyscallArgs *args);
void start_mach(void);
uint32_t mach_task_self_name(void);
uint32_t mach_new_thread_port(void);
int mach_port_has_msgs(uint32_t name);
uint32_t mach_receive(uint32_t name, uint8_t *buffer, uint64_t rcv_size, uint64_t options, uint32_t timeout);

int64_t sys_kqueue(int number, SyscallArgs *args);
int64_t kqueue_create(void);
void kqueue_close(int64_t slot);
void kqueue_fd_closed(int fd);
void kqueue_port_ready(uint32_t port, const uint32_t *sets, int nsets);

typedef struct MacThread {
    struct MacThread *next;
    uint64_t tid;
    uint32_t port;
    DWORD windows_id;
    uint64_t pthread, stack_lo, host_rsp, host_low, host_top;
    uint64_t entry, rsp, arg2, arg3, arg4, arg5;
    uint64_t free_addr, free_size, join_addr;
    int kind, bucket;
    volatile LONG suspend_requested, parked;
    int hard_suspend_count;
    CONTEXT *context;
    uint64_t call_rip, call_rbp;
    volatile int call_class;
    int call_number;
    void *workloop;
    uint32_t workloop_flags;
} MacThread;

MacThread *current_thread(void);
int64_t sys_bsdthread_register(SyscallArgs *args);
int64_t sys_bsdthread_create(SyscallArgs *args);
int64_t sys_bsdthread_terminate(SyscallArgs *args);
int64_t sys_bsdthread_ctl(SyscallArgs *args);
int64_t sys_workq_open(SyscallArgs *args);
int64_t sys_workq_kernreturn(SyscallArgs *args);
int64_t sys_thread_selfid(void);
int64_t sys_ulock_wait(SyscallArgs *args, int is_version_2);
int64_t sys_ulock_wake(SyscallArgs *args);
int64_t sys_psynch(int number, SyscallArgs *args);
_Noreturn void run_main_thread(uint64_t rip, uint64_t rsp, uint64_t argument0, uint64_t argument1, uint64_t argument2,
                               uint64_t argument3);
void set_restart_ranges(const void *ranges, int count);
void sync_restart_ranges(void);
void dump_all_threads(void);
int suspend_thread_port(uint32_t port);
int resume_thread_port(uint32_t port);
int get_thread_state(uint32_t port, uint64_t output[21]);
void park_thread(MacThread *thread);
void print_stack(uint64_t rip, uint64_t frame_pointer, int max);
void signal_semaphore_port(uint32_t name);

_Noreturn void start_dyld(MacImage *mainimg, int argc, char **argv);

int64_t check_code_signature(int fd, int64_t slice, uint64_t signature, uint64_t size, const char *path);
void patch_kernel_calls(uint8_t *bytes, uint64_t length, const char *what);
int is_app_syscall(uint64_t rip);

uint64_t find_mac_function(const char *image, const char *symbol);
void replace_mac_function(const char *image, const char *symbol, void *replacement);
void install_hooks(void);
uint64_t objc_class(const char *text);
uint64_t objc_selector(const char *text);
uint64_t objc_send(uint64_t object, const char *sel, uint64_t address, uint64_t argument2, uint64_t argument3,
                   uint64_t argument4);
void run_on_main_queue(uint64_t milliseconds, MAC void (*function)(void *), void *context);
int handle_trace_point(uint64_t addr, CONTEXT *registers);
void publish_service(const char *name);

uint32_t mach_new_winserver_port(void);
uint32_t mach_new_queue_port(void);
uint32_t mach_new_memory_entry(uint64_t addr, uint64_t size);
void mach_post(uint32_t name, int32_t id, const void *body, uint32_t count, uint32_t flags);
