#pragma once
#define _JWBUF_INCLUDE_IMPL
#include <jw/buffer.h>
#include <jwcxx/bufview.hxx>
#include <jwcxx/strview.hxx>
#include <stdarg.h>
#include <stdio.h>

namespace jwcxx {
struct _buffer_base : protected jw_bufobj_t {
protected:
    _buffer_base() noexcept = default;
public:
    _buffer_base(const _buffer_base &) = delete;
    _buffer_base &operator=(const _buffer_base &) = delete;
    _buffer_base(_buffer_base &&other_rr) : jw_bufobj_t{other_rr} {
        this->buf_data      = nullptr;
        this->buf_length    = 0UL;
        this->buf_capacity  = 0UL;
    }

    jw_bufobj_t *_get_impl() noexcept { return this; }

    virtual ~_buffer_base() noexcept = default;
    virtual bool reserve(size_t size) noexcept = 0;
    virtual bool truncate(size_t length) noexcept = 0;
    virtual bool append(const void *src_p, size_t src_len) noexcept = 0;

    jw_char *data() noexcept { return this->buf_data; }
    const jw_char *data() const noexcept { return this->buf_data; }
    size_t length() const noexcept { return this->buf_length; }
    size_t capacity() const noexcept { return this->buf_capacity; }

    jw_char *begin() noexcept { return this->data(); }
    const jw_char *begin() const noexcept { return this->data(); }
    jw_char *end() noexcept { return this->data() + this->length(); }
    const jw_char *end() const noexcept { return this->data() + this->length(); }

    bool append(const buffer_view &bv_r) noexcept {
        return this->append(bv_r.data(), bv_r.length());
    }

    bool putc(int ch) noexcept { return this->append(&ch, 1); }

    int popc() noexcept {
        if (!this->length()) return -1;
        int ch = *(this->end() - 1);
        --this->buf_length;
        return ch;
    }

    buffer_view get_view() const noexcept {
        return buffer_view(this->data(), this->length());
    }

    void reset() noexcept { this->buf_length = 0UL; }

    int _buf_vprintf(const char *fmt, va_list args) noexcept {
        va_list _args;
        va_copy(_args, args);
        int len = vsnprintf(nullptr, 0UL, fmt, _args);
        va_end(_args);
        if (len < 0) return len;
    
        jw_uoff_t dest_off = this->length();
        jw_size_t new_bufsz = dest_off + len + 1; // size with '\0'
        if (!this->truncate(new_bufsz)) return -1;
        int ret = vsnprintf(this->begin() + dest_off, len + 1, fmt, args);
        this->popc(); // remove '\0'
        return ret;
    }
    int buf_printf(const char *fmt, ...) noexcept {
        va_list args;
        va_start(args, fmt);
        int ret = this->_buf_vprintf(fmt, args);
        va_end(args);
        return ret;
    }
};
using buffer = _buffer_base;

struct dynbuf : public _buffer_base {
    using buffer::append;
public:
    dynbuf() noexcept { jw_dynbuf_init(this); }
    ~dynbuf() noexcept { jw_dynbuf_cleanup(this); }

    bool reserve(size_t size) noexcept override {
        return (jw_dynbuf_reserve(this, size) == 0);
    }
    bool truncate(size_t size) noexcept override {
        return (jw_dynbuf_truncate(this, size) == 0);
    }
    bool append(const void *src_p, size_t src_len) noexcept override {
        return (jw_dynbuf_append(this, src_p, src_len) == 0);
    }
};
struct fixedbuf : public _buffer_base {
    using buffer::append;
public:
    fixedbuf(void *bufp, size_t bufsz) noexcept {
        jw_fixedbuf_init(this, bufp, bufsz);
    }
    ~fixedbuf() noexcept { jw_fixedbuf_cleanup(this); }

    bool reserve(size_t size) noexcept override {
        return (size <= this->capacity()) ? true : false;
    }
    bool truncate(size_t size) noexcept override {
        return (jw_fixedbuf_truncate(this, size) == 0);
    }
    bool append(const void *src_p, size_t src_len) noexcept override {
        return (jw_fixedbuf_append(this, src_p, src_len) == 0);
    }
};
using dyn_buffer = dynbuf;
using fixed_buffer = fixedbuf;

template<typename _Ty>
struct is_buffer {
    static constexpr const bool value = false;
};

template<typename _Ty>
constexpr const auto is_buffer_v = is_buffer<_Ty>::value;

template<>
struct is_buffer<_buffer_base> {
    static constexpr const bool value = true;
};


}