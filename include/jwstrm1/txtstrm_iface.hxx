#pragma once

#include <jwcxx/buffer.hxx>
#include <jwstrm1/stream_iface.hxx>

namespace jwstrm {

struct _text_istrm_only_iface {
    virtual ~_text_istrm_only_iface() noexcept = default;

    virtual int getc() noexcept = 0;
    virtual int peek(
        const char    **out_rembuf_pp,
        jw_size_t      *out_remlen_p
    ) noexcept = 0;
    virtual int readln(
        char       *dest_p,
        jw_size_t   count,
        int         delim_ch,
        jw_size_t  *out_count_p
    ) noexcept = 0;
    virtual int getline(
        jwcxx::buffer  *dest_bufp,
        int             delim_ch
    ) noexcept = 0;
};

struct _text_ostrm_only_iface {
    virtual ~_text_ostrm_only_iface() noexcept = default;

    virtual int putc(int ch) noexcept = 0;
    virtual int _vprintf(
        const char *fmt,
        va_list     args
    ) noexcept = 0;
    virtual int printf(
        const char *fmt,
        ...
    ) noexcept = 0;
};

using text_istrm_only_iface = _text_istrm_only_iface;
using text_ostrm_only_iface = _text_ostrm_only_iface;

struct text_istrm_iface :
    public input_stream_iface,
    public _text_istrm_only_iface
{
    virtual ~text_istrm_iface() noexcept = default;
};

struct text_ostrm_iface :
    public output_stream_iface,
    public _text_ostrm_only_iface
{
    virtual ~text_ostrm_iface() noexcept = default;
};

struct text_strm_iface :
    public stream_iface,
    public _text_istrm_only_iface,
    public _text_ostrm_only_iface
{
    virtual ~text_strm_iface() noexcept = default;
};


}