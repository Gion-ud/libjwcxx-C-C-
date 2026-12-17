#include <jw/hash.h>

jw_u64 jw_fnv1a_hash64(const void* key, jw_size_t len) JW_NOEXCEPT {
    jw_u64 h = 0xcbf29ce484222325ULL;
    jw_size_t i = 0UL;
    while (i < len) {
        h ^= ((const jw_byte*)key)[i++];
        h *= 0x00000100000001b3ULL;
    }
    return h;
}

jw_u32 jw_fnv1a_hash32(const void* key, jw_size_t len) JW_NOEXCEPT {
    jw_u32 h = 0x811C9DC5u;
    jw_size_t i = 0UL;
    while (i < len) {
        h ^= ((const jw_byte*)key)[i++];
        h *= 0x01000193u;
    }
    return h;
}

jw_ulong jw_elf_hash(const char *name) JW_NOEXCEPT {
    jw_ulong h = 0, g = 0;
    jw_byte *ptr = (jw_byte*)name;
    while (*ptr) {
        h = (h << 4) + *ptr++;
        if ((g = h & 0xf0000000)) h ^= g >> 24;
        h &= ~g;
    }
    return h;
}

jw_ulong jw_elf_hash_bytes(const void *name, jw_size_t len) JW_NOEXCEPT {
    jw_ulong h = 0, g = 0;
    jw_byte *ptr = (jw_byte*)name;
    jw_byte *endptr = ptr + len;
    while (ptr != endptr) {
        h = (h << 4) + *ptr++;
        if ((g = h & 0xf0000000)) h ^= g >> 24;
        h &= ~g;
    }
    return h;
}

