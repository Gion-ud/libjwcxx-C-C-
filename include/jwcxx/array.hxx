#pragma once
#include <jw/types.h>
#include <jwcxx/span.hxx>
#include <utility>

namespace jwcxx {
    template <typename _ElemType, size_t _N>
    constexpr size_t c_array_length(const _ElemType (&)[_N]) noexcept {
        return _N;
    }

    template<typename _Type, size_t _Size = 0UL>
    using array_view = jwcxx::span<const _Type, _Size>;

    template<typename _Type, typename ..._Args>
    constexpr auto make_array_view(
        _Args &&...args_rref
    ) noexcept -> array_view<_Type> {
        return make_span<_Type>(std::forward<_Args>(args_rref)...);
    }
}
