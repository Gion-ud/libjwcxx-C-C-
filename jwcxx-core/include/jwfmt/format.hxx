#pragma once
#define FMT_EXCEPTIONS 0
//#define _JWFMT_HAS_LIBJWSTRM 0
#include <fmt/format.h>
#include <fmt/ranges.h>
#include <jwcxx/buffer.hxx>
#include <jwcxx/string.hxx>
#include <fmt/core.h>

#ifndef JWFMT_ARGS
#define JWFMT_ARGS(Args, args_rr) std::forward<_Args>(args_rr)...
#endif

namespace jwfmt {

template<typename _DestBuf, typename ..._Args>
int _format_to_impl(
    _DestBuf *                      dest_bufp,
    fmt::format_string<_Args...>    fmt,
    _Args &&...                     args_rr
) noexcept {
    static_assert(
        jwcxx::is_buffer<_DestBuf>::value ||
        jwcxx::is_string<_DestBuf>::value,
        "_DestBuf must be either a buffer or a string"
    );

    if (!dest_bufp) return -1;

    size_t fmt_len = fmt::formatted_size(fmt, JWFMT_ARGS(_Args, args_rr));
    jw_uoff_t off = dest_bufp->length();

    if (!dest_bufp->truncate(off + fmt_len)) return -1;
    fmt::format_to_n(
        dest_bufp->data() + off,
        fmt_len,
        fmt,
        JWFMT_ARGS(_Args, args_rr)
    );

    return (int)fmt_len;
}

template<typename ..._Args>
int format_to(
    jwcxx::buffer *                 dest_bufp,
    fmt::format_string<_Args...>    fmt,
    _Args &&...                     args_rr
) noexcept {
    return _format_to_impl(dest_bufp, fmt, JWFMT_ARGS(_Args, args_rr));
}

template<
    typename _String,
    typename = std::enable_if_t<jwcxx::is_string<_String>::value>,
    typename ..._Args
>
int format_to(
    _String *                       dest_strp,
    fmt::format_string<_Args...>    fmt,
    _Args &&...                     args_rr
) noexcept {
    return _format_to_impl(dest_strp, fmt, JWFMT_ARGS(_Args, args_rr));
}

using fmt::print;
using fmt::println;

class string : public jwcxx::string {
public:
    string() noexcept = default;

    template<typename... _Args>
    int print(
        fmt::format_string<_Args...>    fmt,
        _Args                         &&...args_rr
    ) noexcept {
        return format_to(this, fmt, JWFMT_ARGS(_Args, args_rr));
    }

    template<typename... _Args>
    int println(
        fmt::format_string<_Args...>    fmt,
        _Args                         &&...args_rr
    ) noexcept {
        return format_to(this, fmt, JWFMT_ARGS(_Args, args_rr));
    }
};

static_assert(jwcxx::is_string<string>::value);

template<typename... _Args>
string format(
    fmt::format_string<_Args...>    fmt,
    _Args &&...                     args_rr
) noexcept {
    string dest = {};
    _format_to_impl(&dest, fmt, JWFMT_ARGS(_Args, args_rr));
    return dest;
}

}


