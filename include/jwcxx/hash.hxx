#pragma once
#include <jw/hash.h>
#include <bits/hash_bytes.h>
#include <jwcxx/bufview.hxx>

namespace jwcxx {

inline jw_size_t _glibcxx_hash_bytes(
    const void *p,
    jw_size_t   len,
    jw_size_t   seed = (jw_size_t)-1L
) noexcept {
    return std::_Hash_bytes(p, len, seed);
}

inline jw_size_t _glibcxx_fnv_hash_bytes(
    const void *p,
    jw_size_t   len,
    jw_size_t   seed = (jw_size_t)-1L
) noexcept {
    return std::_Fnv_hash_bytes(p, len, seed);
}

inline jw_u32 hash32(const void *p, jw_size_t len) noexcept {
    return (jw_u32)_glibcxx_hash_bytes(p, len);
}
inline jw_u64 hash64(const void *p, jw_size_t len) noexcept {
    return (jw_u64)_glibcxx_hash_bytes(p, len);
}

inline jw_u32 hash(const void *p, jw_size_t len) noexcept {
    return hash32(p, len);
}

template<typename _Ty>
inline jw_u32 hash(const _Ty &elem_ref) noexcept {
    return hash(&elem_ref, sizeof(_Ty));
}

inline jw_u32 hash(const jwcxx::buffer_view &key_ref) noexcept {
    return hash(key_ref.data(), key_ref.length());
}


}