#pragma once

#include <jwcxx/buffer.hxx>
#include <jw/panic.h>
#include <initializer_list>
#include <type_traits>

namespace jwcxx {

template<typename _Buffer>
struct _string_base_v2 : protected _Buffer {
    static_assert(is_buffer<_Buffer>::value, "_Buffer must be a buffer");
protected:
    _string_base_v2() noexcept : _Buffer() {};
    ~_string_base_v2() = default;
public:
    using buffer_type = _Buffer;

    using buffer_type::data;
    using buffer_type::putc;
    using buffer_type::popc;
    using buffer_type::begin;
    using buffer_type::end;
    using buffer_type::length;
    using buffer_type::capacity;
    using buffer_type::reserve;
    using buffer_type::truncate;
    using buffer_type::append;
    using buffer_type::reset;

    buffer_type *getbuf() noexcept { return this; }
    const buffer_type *getbuf() const noexcept { return this; }

    explicit operator buffer_type&() noexcept {
        return *this->getbuf();
    }

    explicit operator const buffer_type&() const noexcept {
        return *this->getbuf();
    }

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

template<typename _Ty, typename _Enable = void>
struct is_string : std::false_type {};

template<typename _Ty>
struct is_string<
    _Ty,
    std::enable_if_t<
        is_buffer<typename _Ty::buffer_type>::value &&
        std::is_base_of<_string_base<typename _Ty::buffer_type>, _Ty>::value
    >
> : std::true_type {};

static_assert(is_string<string>::value);


}