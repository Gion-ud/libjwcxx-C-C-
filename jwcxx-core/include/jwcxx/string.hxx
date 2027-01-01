#pragma once

#include <jwcxx/buffer.hxx>
#include <jw/panic.h>
#include <initializer_list>
#include <type_traits>

namespace jwcxx {

template<
    typename _Buffer,
    typename = std::enable_if_t<
        jwcxx::is_buffer_v<_Buffer> ||
        std::is_base_of<jwcxx::buffer, _Buffer>::value,
        bool
    >
>
struct _string_base_v2 : protected _Buffer {
protected:
    _string_base_v2() noexcept : _Buffer() {};
    ~_string_base_v2() = default;
public:
    using buffer::data;
    using buffer::putc;
    using buffer::popc;
    using buffer::begin;
    using buffer::end;
    using buffer::length;
    using buffer::capacity;
    using buffer::reserve;
    using buffer::truncate;
    using buffer::append;
    using buffer::reset;

    buffer *getbuf() noexcept { return this; }
    const buffer *getbuf() const noexcept { return this; }

    const char *get_cstr() noexcept {
        if (!this->putc('\0')) return nullptr;
        this->popc();
        return this->data();
    }

    bool append(const char *cstr) noexcept {
        return this->append(cstr, strlen(cstr));
    }
    bool append(const _string_base_v2 &str_r) noexcept {
        return this->append(string_view(str_r.data(), str_r.length()));
    }

    bool append_bulk(const std::initializer_list<const char *> &cstr_list_ref, const char *delim_cstr = "") noexcept {
        for (const char *cstr : cstr_list_ref) {
            if (!this->append(cstr) || !this->append(delim_cstr)) {
                return false;
            }
        }
        return true;
    }
    bool append_bulk(const std::initializer_list<string_view> &sv_list_ref, const char *delim_cstr = "") noexcept {
        for (const string_view &svr : sv_list_ref) {
            if (!this->append(svr) || !this->append(delim_cstr))
                return false;
        }
        return true;
    }

    string_view get_view() const noexcept { return buffer_view(this->data(), this->length()); }

    int _append_vprintf(const char *fmt, va_list args) noexcept {
        return this->_buf_vprintf(fmt, args);
    }

    int append_printf(const char *fmt, ...) noexcept {
        va_list args;
        va_start(args, fmt);
        int ret = this->_append_vprintf(fmt, args);
        va_end(args);
        return ret;
    }
};

struct dyn_string_v2 : public _string_base_v2<dyn_buffer> {
public:
    using String = _string_base_v2<dyn_buffer>;

    dyn_string_v2() noexcept : String() {}
    dyn_string_v2(const char *cstr) noexcept : String() {
        this->append(cstr);
    }
    dyn_string_v2(const string_view &sv_r) noexcept : String() {
        this->append(sv_r);
    }
    ~dyn_string_v2() noexcept = default;

    dyn_string_v2(const dyn_string_v2 &other_r) noexcept : String() {
        this->append(other_r);
    }
    dyn_string_v2 &operator=(const dyn_string_v2 &rhs_r) noexcept {
        if (this == &rhs_r) return *this;
        this->~dyn_string_v2();
        return *::new (this) dyn_string_v2(rhs_r);
    }
};

template<typename _Buffer>
using _string_base = _string_base_v2<_Buffer>;

using string = dyn_string_v2;

}