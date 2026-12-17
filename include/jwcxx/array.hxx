#pragma once
#include <jw/types.h>
#include <jwcxx/span.hxx>

namespace jwcxx {

template <typename _ElemType, size_t _N>
constexpr size_t c_array_length(const _ElemType (&)[_N]) noexcept {
    return _N;
}

template<typename _Type>
using array_view = jwcxx::span<const _Type>;

template<typename _Type>
inline auto make_array_view(_Type *ptr, size_t cnt) noexcept {
    return array_view<_Type>(ptr, cnt);
}

template<typename _Type, size_t _Size = 0UL>
inline auto make_array_view(_Type (&c_arr)[_Size]) noexcept {
    return array_view<_Type>(c_arr);
}

template<typename _Ty>
_Ty *copy(_Ty *dest_begin_p, const _Ty *src_begin_p, const _Ty *src_end_p) noexcept {
    jw_ptrdiff_t _count = src_end_p - src_begin_p;
    memcpy(dest_begin_p, src_begin_p, _count * sizeof(_Ty));
    return dest_begin_p + _count;
}
template<typename _Ty, size_t _N = 0UL>
using array = _Ty[_N];

}
