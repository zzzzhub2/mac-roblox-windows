#pragma once
#include "kernel.h"

void mach_add_send(uint32_t name);

typedef struct {
    uint8_t *bytes;
    uint32_t size;
    int is_complex;
} RpcReply;

static inline void reply_u32(RpcReply *reply, uint32_t value) {
    memcpy(reply->bytes + reply->size, &value, 4);
    reply->size += 4;
}

static inline void reply_u64(RpcReply *reply, uint64_t value) {
    memcpy(reply->bytes + reply->size, &value, 8);
    reply->size += 8;
}

static inline void reply_ndr(RpcReply *reply) {
    static const uint8_t ndr[8] = {0, 0, 0, 0, 1, 0, 0, 0};
    memcpy(reply->bytes + reply->size, ndr, 8);
    reply->size += 8;
}

static inline void reply_result(RpcReply *reply, uint32_t kernel_result) {
    reply->size = 0;
    reply->is_complex = 0;
    reply_ndr(reply);
    reply_u32(reply, kernel_result);
}

static inline void reply_words(RpcReply *reply, const uint32_t *w, uint32_t have, uint32_t want) {
    uint32_t current = have < want ? have : want;
    reply_u32(reply, current);
    for (uint32_t i = 0; i < current; i++) {
        reply_u32(reply, w[i]);
    }
}

static inline void reply_port(RpcReply *reply, uint32_t name) {
    reply->size = 0;
    reply->is_complex = 1;
    reply_u32(reply, 1);
    reply_u32(reply, name);
    reply_u32(reply, 0);
    reply_u32(reply, 17u << 16);
    mach_add_send(name);
}

#define REQUEST_U32(offset) (*(const uint32_t *)(request_bytes + (offset)))
#define REQUEST_U64(offset) (*(const uint64_t *)(request_bytes + (offset)))
#define UNKNOWN_CALL ((uint32_t)-303)

void answer_window_server_call(uint32_t port, int id, const uint8_t *request_bytes, uint32_t size, RpcReply *reply,
                               uint64_t rbp);
