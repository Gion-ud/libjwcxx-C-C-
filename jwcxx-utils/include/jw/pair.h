#pragma once

#ifndef __cplusplus
#define _JW_UNNAMED_PAIR_TYPE(T1, T2) \
    struct {        \
        T1  key;    \
        T2  value;  \
    }

#define jw_pair_type(T1, T2) _JW_UNNAMED_PAIR_TYPE(T1, T2)

#else
namespace jwcxx {
template<typename _T1, typename _T2>
struct pair {
    _T1 key     = {};
    _T2 value   = {};

    pair() noexcept {}
    pair(const _T1 &_k_r = {}, const _T2 &_v_r = {}) noexcept :
        key(_k_r), value(_v_r) {}
};
}
#endif