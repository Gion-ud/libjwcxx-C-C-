#pragma once

#define jw_align_off(off, align_size) (\
    ((off) + (align_size) - 1) &~ ((align_size) - 1)\
)

#define jw_is_aligned(off, align_size) (\
    (jw_align_off(off, align_size) == off)\
)

#define jw_is_pow2(num) (\
    ((num) > 0) && \
    (((num) & ((num) - 1)) == 0)\
)

#define JW_ALIGNED(alignsz) __attribute__((__aligned__(alignsz)))
#define JW_ALIGNOF(Type) __alignof__(Type)




#include <stdint.h>
#include <stdalign.h>


static inline uint32_t jw_u32_next_pow2(uint32_t x) {
    return (!x) ? 1u : 1u << (32 - __builtin_clz(x - 1));
}

static inline uint64_t jw_u64_next_pow2(uint64_t x) {
    return (!x) ? 1ULL : 1ULL << (64ULL - __builtin_clz(x - 1));
}

#ifdef __cplusplus
namespace jwcxx {
template<size_t _Align>
inline size_t align_up_size(size_t size) noexcept {
    return jw_align_off(size, _Align);
}
template<size_t _Align>
inline bool is_aligned(size_t size) noexcept {
    return jw_is_aligned(size, _Align);
}

}

#endif

