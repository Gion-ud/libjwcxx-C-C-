#pragma once
#define FMT_EXCEPTIONS 0
//#define _JWFMT_HAS_LIBJWSTRM 0
#include <fmt/format.h>
#include <fmt/ranges.h>
#include <jwcxx/buffer.hxx>
#include <jwcxx/string.hxx>
#include <fmt/core.h>

#if _JWFMT_HAS_LIBJWSTRM
#include <jwstrm1/fstream.hxx>
#include <jwstrm1/stream.hxx>
#endif

#ifndef JWFMT_ARGS
#define JWFMT_ARGS(args_rr) std::forward<_Args>(args_rr)...
#endif

namespace jwfmt {

template<typename _DestBuf, typename... _Args>
int _format_to_impl(
    _DestBuf                       *dest_bufp,
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
    if (!dest_bufp) return -1;

    size_t fmt_len = fmt::formatted_size(fmt, JWFMT_ARGS(args_rr));
    jw_uoff_t off = dest_bufp->length();

    if (!dest_bufp->truncate(off + fmt_len)) return -1;
    fmt::format_to_n(
        dest_bufp->data() + off,
        fmt_len,
        fmt,
        JWFMT_ARGS(args_rr)
    );

    return (int)fmt_len;
}

template<typename ..._Args>
int format_to(
    jwcxx::buffer                  *dest_bufp,
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
    return _format_to_impl(dest_bufp, fmt, JWFMT_ARGS(args_rr));
}

template<typename _Buffer, typename ..._Args>
int format_to(
    jwcxx::_string_base<_Buffer>   *dest_strp,
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
    return _format_to_impl(dest_strp, fmt, JWFMT_ARGS(args_rr));
}


#if _JWFMT_HAS_LIBJWSTRM
template<typename _JwStrm, typename... _Args>
inline int _print_impl(
    _JwStrm            *osp,    
    fmt::string_view    fmt,
    _Args             &&...args_rr
) noexcept {
    if (!osp) return -1;
    static jwcxx::dynbuf s_buf = {};
    s_buf.reset();
    if (_format_to_impl(&s_buf, fmt, JWFMT_ARGS(args_rr)) < 0) return -1;
    jw_size_t nwritten = 0UL;
    return (osp->write(s_buf.data(), s_buf.length(), &nwritten))
        ? -1 : (int)nwritten;
}

template<typename _JwStrm, typename... _Args>
inline int _println_impl(
    _JwStrm                        *osp,    
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
    if (!osp) return -1;

    thread_local jwcxx::dynbuf s_buf = {};
    s_buf.reset();

    if (_format_to_impl(&s_buf, fmt, JWFMT_ARGS(args_rr)) < 0) return -1;

    jw_size_t nwritten = 0UL;
    if (osp->write(s_buf.data(), s_buf.length(), &nwritten)) return -1;

    jw_size_t nwritten1 = 0UL;
    return (osp->write("\n", 1, &nwritten1)) ? -1 : (int)nwritten + nwritten1;
}
#endif

template<typename... _Args>
inline void print(
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
#if _JWFMT_HAS_LIBJWSTRM
    _print_impl(jwstrm::cout, fmt, JWFMT_ARGS(args_rr));
#else // _JWFMT_HAS_LIBJWSTRM
    fmt::print(stdout, fmt, JWFMT_ARGS(args_rr));
#endif // _JWFMT_HAS_LIBJWSTRM
}

template<typename... _Args>
inline void println(
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
#if _JWFMT_HAS_LIBJWSTRM
    _println_impl(jwstrm::cout, fmt, JWFMT_ARGS(args_rr));
#else // _JWFMT_HAS_LIBJWSTRM
    fmt::println(stdout, fmt, JWFMT_ARGS(args_rr));
#endif // _JWFMT_HAS_LIBJWSTRM
}

#if _JWFMT_HAS_LIBJWSTRM
template<typename _JWSTRM, typename... _Args>
inline int strm_print(
    _JWSTRM                        *ostrm_p,
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
    return _print_impl(ostrm_p, fmt, JWFMT_ARGS(args_rr));
}

template<typename _JWSTRM, typename... _Args>
inline int strm_println(
    _JWSTRM                        *ostrm_p,
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
    return _println_impl(ostrm_p, fmt, JWFMT_ARGS(args_rr));
}
#endif // _JWFMT_HAS_LIBJWSTRM

inline void flush() noexcept {
#if _JWFMT_HAS_LIBJWSTRM
    jwstrm::cout->flush();
#endif // _JWFMT_HAS_LIBJWSTRM
}

template<typename... _Args>
inline void cfile_print(
    FILE                           *ostrm_p,
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
    fmt::print(ostrm_p, fmt, JWFMT_ARGS(args_rr));
}

template<typename... _Args>
inline void cfile_println(
    FILE                           *ostrm_p,
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
    fmt::println(ostrm_p, fmt, JWFMT_ARGS(args_rr));
}

class string : public jwcxx::string {
public:
    string() noexcept = default;

    template<typename... _Args>
    int print(
        fmt::format_string<_Args...>    fmt,
        _Args                         &&...args_rr
    ) noexcept {
        return format_to(this, fmt, JWFMT_ARGS(args_rr));
    }

    template<typename... _Args>
    int println(
        fmt::format_string<_Args...>    fmt,
        _Args                         &&...args_rr
    ) noexcept {
        return format_to(this, fmt, JWFMT_ARGS(args_rr));
    }
};

template<typename... _Args>
string format(
    fmt::format_string<_Args...>    fmt,
    _Args                         &&...args_rr
) noexcept {
    string dest = {};
    _format_to_impl(&dest, fmt, JWFMT_ARGS(args_rr));
    return dest;
}

}


