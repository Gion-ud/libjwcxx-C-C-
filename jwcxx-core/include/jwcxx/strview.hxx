#pragma once
#include <jw/types.h>
#include <jw/hash.h>
#include <string.h>
#include <iostream>
#include <jwcxx/bufview.hxx>

namespace jwcxx {

struct string_view : public buffer_view {
public:
    using buffer_view::data;
    using buffer_view::length;

    string_view() noexcept : buffer_view() {}
    string_view(const buffer_view &bv_r) noexcept : buffer_view(bv_r) {}
    string_view(const char *cstr) noexcept :
        buffer_view(cstr, (cstr) ? strlen(cstr) : 0UL) {}

    string_view(const void *data, size_t length) noexcept :
        buffer_view(data, length) {}

    template<size_t _N>
    string_view(const char (&cstr_r)[_N]) noexcept :
        buffer_view(cstr_r, _N - 1)
    {
        static_assert(_N > 0, "");   
    }

}; // struct string_view

inline std::ostream &operator<<(
    std::ostream       &os_ref,
    const string_view  &strview_ref
) {
    return os_ref.write(strview_ref.data(), strview_ref.length());
}

}
