#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00

#include "kernel.h"
#include "functions.h"
#include <bcrypt.h>

static uint32_t read_big_endian(const uint8_t *bytes) {
    return (uint32_t)bytes[0] << 24 | (uint32_t)bytes[1] << 16 | (uint32_t)bytes[2] << 8 | bytes[3];
}

static int sha256(const void *data, uint32_t count, uint8_t out[32]) {
    static BCRYPT_ALG_HANDLE algorithm;
    if (!algorithm && BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, NULL, 0)) {
        return 0;
    }
    return BCryptHash(algorithm, NULL, 0, (PUCHAR)data, count, out, 32) == 0;
}

int64_t check_code_signature(int fd, int64_t slice, uint64_t signature, uint64_t size, const char *path) {
    if (size < 12 || size > (64u << 20)) {
        return -MAC_EINVAL;
    }
    uint8_t *bytes = malloc(size), *page = NULL;
    int64_t result = -MAC_EPERM;
    if (fd_read_host(fd, bytes, size, slice + (int64_t)signature) != (int)size ||
        read_big_endian(bytes) != 0xFADE0CC0) {
        goto out;
    }
    uint32_t count = read_big_endian(bytes + 8);
    for (uint32_t i = 0; i < count && 12 + (uint64_t)i * 8 + 8 <= size; i++) {
        uint32_t offset = read_big_endian(bytes + 12 + i * 8 + 4);
        if (offset > size - 44) {
            continue;
        }
        const uint8_t *code_directory = bytes + offset;
        if (read_big_endian(code_directory) != 0xFADE0C02 || code_directory[37] != 2 || code_directory[36] != 32 ||
            code_directory[39] > 16) {
            continue;
        }
        uint32_t length = read_big_endian(code_directory + 4), hoff = read_big_endian(code_directory + 16),
                 slots = read_big_endian(code_directory + 28), limit = read_big_endian(code_directory + 32),
                 page_size = 1u << code_directory[39];
        if (length > size - offset || hoff > length || (uint64_t)slots * 32 > length - hoff ||
            (uint64_t)slots * page_size < limit) {
            goto out;
        }
        page = malloc(page_size);
        for (uint32_t k = 0; k < slots; k++) {
            uint32_t want = limit - k * page_size < page_size ? limit - k * page_size : page_size;
            uint8_t data_bytes[32];
            if (fd_read_host(fd, page, want, slice + (int64_t)k * page_size) != (int)want ||
                !sha256(page, want, data_bytes) || memcmp(data_bytes, code_directory + hoff + k * 32, 32)) {
                LOG_ERROR("code signature: page %u of %s does not match, refusing to load it", k, path);
                goto out;
            }
        }
        LOG_INFO("code signature of %s verified (%u pages)", path, slots);
        result = limit;
        goto out;
    }
out:
    free(page);
    free(bytes);
    return result;
}

static uint64_t g_app_syscalls[4096];
static int g_app_syscall_count;

int is_app_syscall(uint64_t rip) {
    for (int i = 0; i < g_app_syscall_count; i++) {
        if (g_app_syscalls[i] == rip) {
            return 1;
        }
    }
    return 0;
}

void patch_kernel_calls(uint8_t *bytes, uint64_t length, const char *what) {
    int gs_count = 0, syscall_count = 0;
    for (uint64_t i = 0; i + 10 <= length; i++) {
        if (bytes[i] == 0x65) {
            uint64_t k = i + 1;
            if ((bytes[k] & 0xF0) == 0x40) {
                k++;
            }
            if (bytes[k] == 0x0F) {
                k++;
            }
            if ((bytes[k + 1] & 0xC7) == 0x04 && bytes[k + 2] == 0x25 && *(uint32_t *)(bytes + k + 3) < 0x1000) {
                bytes[i] = 0x64;
                gs_count++;
            }
        } else if (bytes[i] == 0xB8 && bytes[i + 4] >= 1 && bytes[i + 4] <= 3 && bytes[i + 3] == 0) {
            for (uint64_t k = i + 5; k < i + 12 && k + 2 <= length; k++) {
                if (bytes[k] == 0x0F && bytes[k + 1] == 0x05 && g_app_syscall_count < 4096) {
                    bytes[k + 1] = 0x0B;
                    g_app_syscalls[g_app_syscall_count++] = (uint64_t)(bytes + k);
                    syscall_count++;
                    break;
                }
            }
        }
    }
    if (gs_count || syscall_count) {
        LOG_INFO("%s: %d thread-local accesses and %d direct syscalls redirected", what, gs_count, syscall_count);
    }
}
