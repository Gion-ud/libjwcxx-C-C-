#pragma once
#include <jw/types.h>
#include <jw/hash.h>
#include <string.h>
#include <iostream>
#include <jwcxx/bufview.hxx>
#include <jwcxx/hash.hxx>

namespace jwcxx {

struct string_view : public buffer_view {
public:
    string_view() noexcept : buffer_view() {}
    string_view(const buffer_view &bv_r) noexcept : buffer_view(bv_r) {}
    string_view(const char *cstr) noexcept :
        buffer_view(
            static_cast<const char*>(cstr),
            (cstr) ? strlen(cstr) : 0UL
        ) {}

    string_view(const void *data, size_t length) noexcept :
        buffer_view(static_cast<const char*>(data), length) {}

    template<size_t _N>
    string_view(const char (&cstr_r)[_N]) noexcept :
        buffer_view(cstr_r, _N - 1)
    {
        static_assert(_N > 0, "");   
    }

    const char *data() const noexcept {
        return reinterpret_cast<const char*>(this->buffer_view::data());
    }
    uint32_t hash32() const noexcept {
        return jwcxx::hash32(this->data(), this->length());
    }
}; // struct string_view

inline jw_u32 hash(const jwcxx::string_view &key_ref) noexcept {
    return hash(key_ref.data(), key_ref.length());
}

inline std::ostream &operator<<(
    std::ostream       &os_ref,
    const string_view  &strview_ref
) {
    return os_ref.write(strview_ref.data(), strview_ref.length());
}

}
