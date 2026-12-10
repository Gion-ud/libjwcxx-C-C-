#pragma once
#include <stddef.h>

namespace jwcxx {
    namespace c_array {
        template <typename ElemType, size_t N>
        constexpr size_t length(const ElemType (&)[N]) noexcept { return N; }
    }

    template<typename T>
    struct array_view {
    private:
        const T    *m_arr;
        size_t      m_arrlen;
    public:
        constexpr array_view() noexcept : m_arr(nullptr), m_arrlen(0UL) {}
        constexpr array_view(const T *c_arr, size_t c_arrlen) noexcept :
            m_arr(c_arr), m_arrlen(c_arrlen) {}

        constexpr size_t size() const noexcept { return m_arrlen; }
        constexpr size_t length() const noexcept { return m_arrlen; }
        constexpr const T *data() const noexcept { return this->m_arr; }
        constexpr const T *begin() const noexcept { return this->m_arr; }
        constexpr const T *end() const noexcept { return this->m_arr + m_arrlen; }
        const T &operator[](size_t idx) const noexcept { return this->m_arr[idx]; }
    };

    template<typename T>
    constexpr array_view<T> make_array_view(
        const T    *c_arr,
        size_t      c_arrlen
    ) noexcept { return array_view<T>(c_arr, c_arrlen); }

    template<typename _Type, size_t _N>
    constexpr array_view<_Type> make_c_array_view(
        const _Type (&c_arr_r)[_N]
    ) noexcept { return array_view<_Type>(c_arr_r, _N); }
}
