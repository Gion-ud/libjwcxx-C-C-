#pragma once
#include <stddef.h>

static inline unsigned long jw_elf_hash(const char *name) {
    unsigned long h = 0, g = 0;
    unsigned char *ptr = (unsigned char*)name;
    while (*ptr) {
        h = (h << 4) + *ptr++;
        if ((g = h & 0xf0000000)) h ^= g >> 24;
        h &= ~g;
    }
    return h;
}

static inline unsigned long jw_elf_hash_bytes(
    const void *name,
    size_t      len
) {
    unsigned long h = 0, g = 0;
    unsigned char *ptr = (unsigned char*)name;
    unsigned char *endptr = ptr + len;
    while (ptr != endptr) {
        h = (h << 4) + *ptr++;
        if ((g = h & 0xf0000000)) h ^= g >> 24;
        h &= ~g;
    }
    return h;
}

