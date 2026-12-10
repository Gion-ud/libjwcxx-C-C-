#pragma once

#include <cstddef>
//#include <type_traits>
//#include <utility>
//#include <span>
#include <jwcxx/array.hxx>
#include <jwcxx/bufview.hxx>
#include <cassert>

namespace jwcxx {
using byte_t = unsigned char;

template<typename _Type, size_t _Size = 0UL>
struct span {
private:
    _Type  *m_ptr;
    size_t  m_count;
public:
    span(_Type (&c_arr)[_Size]) noexcept : m_ptr(c_arr), m_count(_Size) {}
    span(_Type *ptr, size_t count) noexcept : m_ptr(ptr), m_count(count) {}
    _Type *data() noexcept { return m_ptr; }
    size_t length() noexcept { return m_count; }
    _Type *begin() noexcept { return this->data(); }
    _Type *end() noexcept { return this->data() + this->length(); }
    _Type &operator[](size_t idx) noexcept {
        assert(idx < m_count);
        return this->m_ptr[idx];
    }
};

template<typename _Type, size_t _Size = 0UL>
inline auto make_span(_Type *ptr, size_t cnt) noexcept {
    return span<_Type, _Size>(ptr, cnt);
}

template<typename _Type, size_t _Size = 0UL>
inline auto make_span(_Type (&c_arr)[_Size]) noexcept {
    return span<_Type, _Size>(c_arr);
}


}