#pragma once
#include <stddef.h>
#include <stdint.h>

static inline uint64_t jw_fnv1a_hash64(const void* key, size_t len) {
    uint64_t h = 0xcbf29ce484222325ULL;
    size_t i = 0UL;
    while (i < len) {
        h ^= ((const uint8_t*)key)[i++];
        h *= 0x00000100000001b3ULL;
    }
    return h;
}

static inline uint32_t jw_fnv1a_hash32(const void* key, size_t len) {
    uint32_t h = 0x811C9DC5u;
    size_t i = 0UL;
    while (i < len) {
        h ^= ((const uint8_t*)key)[i++];
        h *= 0x01000193u;
    }
    return h;
}

