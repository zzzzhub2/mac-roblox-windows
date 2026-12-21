#include "kernel.h"
#include "functions.h"
#include "mac_libraries.h"

typedef struct {
    int64_t sig;
    volatile LONG state;
    volatile LONG waiters;
} RwLock;

#define LOCK_SIGNATURE 0x2DA8B3B4

static void wait_for_lock(RwLock *lock, LONG seen) {
    InterlockedIncrement(&lock->waiters);
    if (lock->state == seen) {
        WaitOnAddress(&lock->state, &seen, sizeof seen, INFINITE);
    }
    InterlockedDecrement(&lock->waiters);
}

static MAC int hook_rwlock_tryrdlock(RwLock *lock) {
    for (;;) {
        LONG value = lock->state;
        if (value < 0) {
            return MAC_EBUSY;
        }
        if (InterlockedCompareExchange(&lock->state, value + 1, value) == value) {
            return 0;
        }
    }
}

static MAC int hook_rwlock_rdlock(RwLock *lock) {
    for (int spin = 0;; spin++) {
        if (!hook_rwlock_tryrdlock(lock)) {
            return 0;
        }
        if (spin < 64) {
            YieldProcessor();
        } else {
            wait_for_lock(lock, -1);
        }
    }
}

static MAC int hook_rwlock_trywrlock(RwLock *lock) {
    return InterlockedCompareExchange(&lock->state, -1, 0) == 0 ? 0 : MAC_EBUSY;
}

static MAC int hook_rwlock_wrlock(RwLock *lock) {
    for (int spin = 0;; spin++) {
        LONG value = lock->state;
        if (value == 0) {
            if (!hook_rwlock_trywrlock(lock)) {
                return 0;
            }
            continue;
        }
        if (spin < 64) {
            YieldProcessor();
        } else {
            wait_for_lock(lock, value);
        }
    }
}

static MAC int hook_rwlock_unlock(RwLock *lock) {
    for (;;) {
        LONG value = lock->state;
        if (value == 0) {
            return MAC_EPERM;
        }
        LONG previous = value < 0 ? 0 : value - 1;
        if (InterlockedCompareExchange(&lock->state, previous, value) == value) {
            if (lock->waiters) {
                WakeByAddressAll((void *)&lock->state);
            }
            return 0;
        }
    }
}

static MAC int hook_rwlock_init(RwLock *lock, const void *attr) {
    (void)attr;
    memset(lock, 0, 200);
    lock->sig = LOCK_SIGNATURE;
    return 0;
}

static MAC int hook_rwlock_destroy(RwLock *lock) {
    if (lock->state) {
        return MAC_EBUSY;
    }
    lock->sig = 0;
    return 0;
}

void install_rwlock_hooks(void) {
    replace_mac_function(LIBRARY_PTHREAD, "_pthread_rwlock_init", hook_rwlock_init);
    replace_mac_function(LIBRARY_PTHREAD, "_pthread_rwlock_destroy", hook_rwlock_destroy);
    replace_mac_function(LIBRARY_PTHREAD, "_pthread_rwlock_rdlock", hook_rwlock_rdlock);
    replace_mac_function(LIBRARY_PTHREAD, "_pthread_rwlock_tryrdlock", hook_rwlock_tryrdlock);
    replace_mac_function(LIBRARY_PTHREAD, "_pthread_rwlock_wrlock", hook_rwlock_wrlock);
    replace_mac_function(LIBRARY_PTHREAD, "_pthread_rwlock_trywrlock", hook_rwlock_trywrlock);
    replace_mac_function(LIBRARY_PTHREAD, "_pthread_rwlock_unlock", hook_rwlock_unlock);
}
