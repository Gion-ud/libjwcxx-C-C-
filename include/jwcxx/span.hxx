#pragma once

#include <jw/types.h>
//#include <type_traits>
//#include <utility>
//#include <span>
#include <jwcxx/bufview.hxx>
#include <jw/panic.h>

namespace jwcxx {
using byte_t = unsigned char;

template<typename _Type, size_t _Size = 0UL>
struct span {
private:
    _Type      *m_ptr   = nullptr;
    jw_size_t  m_count = 0UL;
public:
    using _It = _Type *;

    span() noexcept = default;
    span(_Type (&c_arr)[_Size]) noexcept : m_ptr(c_arr), m_count(_Size) {}
    span(_Type *ptr, size_t count) noexcept : m_ptr(ptr), m_count(count) {}
    span(_It _begin, _It _end) noexcept : m_ptr(_begin), m_count((jw_size_t)(_end - _begin)) {}

    _Type *data() noexcept { return m_ptr; }
    const _Type *data() const noexcept { return m_ptr; }
    jw_size_t length() const noexcept { return m_count; }

    _It begin() noexcept { return this->data(); }
    _It end() noexcept { return this->data() + this->length(); }

    _Type &front() noexcept {
        JW_PANIC_IF(!m_count);
        return *(this->begin());
    }
    _Type &back() noexcept {
        JW_PANIC_IF(!m_count);
        return *(this->end() - 1);
    }

    _Type &operator[](size_t idx) noexcept {
        JW_PANIC_IF(idx >= m_count);
        return this->m_ptr[idx];
    }

    _Type *get(size_t idx) noexcept {
        return (idx >= m_count) ? nullptr : this->m_ptr[idx];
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