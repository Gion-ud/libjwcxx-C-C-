#pragma once

#include <jw/types.h>

namespace jwcxx {

struct buffer_view : public jw_buffer_view {
public:
    buffer_view() noexcept : jw_buffer_view{} {}
    buffer_view(const void *data, jw_size_t length) noexcept :
        jw_buffer_view{ (char*)data, length } {}

    buffer_view(const buffer_view &bv_r) noexcept :
        jw_buffer_view{ bv_r.data(), bv_r.length() } {}

    const jw_char *data() const noexcept {
        return this->buf_data;
    }
    jw_size_t length() const noexcept {
        return this->buf_length;
    }
}; // struct string_view



}