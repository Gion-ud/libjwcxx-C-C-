#pragma once
#include <jw/types.h>
#include <jw/compiler.h>

JW_EXPORT jw_u64 jw_fnv1a_hash64(const void* key, jw_size_t len) JW_NOEXCEPT;
JW_EXPORT jw_u32 jw_fnv1a_hash32(const void* key, jw_size_t len) JW_NOEXCEPT;
JW_EXPORT jw_ulong jw_elf_hash(const char *name) JW_NOEXCEPT;
JW_EXPORT jw_ulong jw_elf_hash_bytes(const void *name, jw_size_t len) JW_NOEXCEPT;

typedef jw_u32 (*jw_hash32_fn_t)(const void *, jw_size_t);

