#include <jw/panic.h>
#include <jwstrm1/stream.h>
#include "_bufstrm.hxx"
#include "_adaptor.hxx"

namespace jwstrm {

struct _stream_common_base_impl {
protected:
    streambuf  *m_sbufp = nullptr;
public:
    _stream_common_base_impl(streambuf *sbufp) noexcept : m_sbufp(sbufp) {}

/*
    int swap_strmbuf(streambuf **sbuf_pp) noexcept {
        streambuf *old_sbufp = m_sbufp;
        m_sbufp = *sbuf_pp;
        *sbuf_pp = old_sbufp;
        return JWSTRM_OK;
    }
*/
    ~_stream_common_base_impl() = default;

    int _get_storage_impl(
        streambuf **out_storage_pp
    ) const noexcept {
        if (!out_storage_pp) return JWSTRM_EINVAL;
        *out_storage_pp = m_sbufp;
        return JWSTRM_OK;
    }
};

struct _input_stream_impl : _stream_common_base_impl, text_istrm_iface {
public:
    _input_stream_impl(streambuf *sbufp) noexcept :
        _stream_common_base_impl(sbufp),
        text_istrm_iface() {}

    ~_input_stream_impl() override = default;

    // _stream_common_base
    int close() noexcept override {
        ::delete this;
        return JWSTRM_OK;
    }

    int get_storage(
        streambuf **out_storage_pp
    ) const noexcept override {
        return this->_get_storage_impl(out_storage_pp);
    }

    // input_stream_only_iface
    int read(
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_rd::read(m_sbufp, dest_p, count, out_count_p);
    }

    int read_at(
        jw_uoff_t   uoffset,
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_rd::read_at(m_sbufp, uoffset, dest_p, count, out_count_p);
    }

    int seek_rpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept override {
        return _sbuf_rd::seek_rpos(m_sbufp, offset, origin, out_uoffset_p);
    }

    // text_istrm_only_iface
    int getc() noexcept override {
        return _sbuf_rdtxt::getc(m_sbufp);
    }

    int peek(
        const char    **out_rembuf_pp,
        jw_size_t      *out_remlen_p
    ) noexcept override {
        return _sbuf_rdtxt::peek(m_sbufp, out_rembuf_pp, out_remlen_p);
    }

    int readln(
        char       *dest_p,
        jw_size_t   dest_len,
        int         delim_ch,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_rdtxt::readln(m_sbufp, dest_p, dest_len, delim_ch, out_count_p);
    }

    int getline(
        jwcxx::buffer  *dest_bufp,
        int             delim_ch
    ) noexcept override {
        return _sbuf_rdtxt::getline(m_sbufp, dest_bufp, delim_ch);
    }
};

struct _output_stream_impl : _stream_common_base_impl, text_ostrm_iface {
public:
    _output_stream_impl(streambuf *sbufp) noexcept :
        _stream_common_base_impl(sbufp), text_ostrm_iface() {}

    ~_output_stream_impl() override = default;

    // _stream_common_base_impl
    int close() noexcept override {
        ::delete this;
        return JWSTRM_OK;
    }

    int get_storage(
        streambuf **out_storage_pp
    ) const noexcept override {
        return this->_get_storage_impl(out_storage_pp);
    }

    // output_stream_only_iface
    int write(
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_wr::write(m_sbufp, src_p, count, out_count_p);
    }

    int write_at(
        jw_uoff_t   uoffset,
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_wr::write_at(m_sbufp, uoffset, src_p, count, out_count_p);
    }

    int seek_wpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept override {
        return _sbuf_wr::seek_wpos(m_sbufp, offset, origin, out_uoffset_p);
    }

    int truncate(
        jw_size_t   length,
        jw_size_t  *out_length_p
    ) noexcept override {
        return _sbuf_wr::truncate(m_sbufp, length, out_length_p);
    }

    int flush() noexcept override {
        return _sbuf_wr::flush(m_sbufp);
    }

    int sync() noexcept override {
        return _sbuf_wr::sync(m_sbufp);
    }

    // text_ostrm_only_iface
    int putc(int ch) noexcept override {
        return _sbuf_wrtxt::putc(m_sbufp, ch);
    }

    int _vprintf(
        const char *fmt,
        va_list     args
    ) noexcept override {
        return _sbuf_wrtxt::_vprintf(m_sbufp, fmt, args);
    }

    int printf(
        const char *fmt,
        ...
    ) noexcept override {
        va_list args;
        va_start(args, fmt);
        int ret = this->_vprintf(fmt, args);
        va_end(args);
        return ret;
    }
};

struct _stream_impl : _stream_common_base_impl, text_strm_iface {
public:
    _stream_impl(streambuf *sbufp) noexcept :
        _stream_common_base_impl(sbufp),
        text_strm_iface() {}

    ~_stream_impl() override = default;

    // _stream_common_base
    int close() noexcept override {
        ::delete this;
        return JWSTRM_OK;
    }

    int get_storage(
        streambuf **out_storage_pp
    ) const noexcept override {
        return this->_get_storage_impl(out_storage_pp);
    }

    // input_stream_only_iface
    int read(
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_rd::read(m_sbufp, dest_p, count, out_count_p);
    }

    int read_at(
        jw_uoff_t   uoffset,
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_rd::read_at(m_sbufp, uoffset, dest_p, count, out_count_p);
    }

    int seek_rpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept override {
        return _sbuf_rd::seek_rpos(m_sbufp, offset, origin, out_uoffset_p);
    }

    // text_istrm_only_iface
    int getc() noexcept override {
        return _sbuf_rdtxt::getc(m_sbufp);
    }

    int peek(
        const char    **out_rembuf_pp,
        jw_size_t      *out_remlen_p
    ) noexcept override {
        return _sbuf_rdtxt::peek(m_sbufp, out_rembuf_pp, out_remlen_p);
    }

    int readln(
        char       *dest_p,
        jw_size_t   dest_len,
        int         delim_ch,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_rdtxt::readln(m_sbufp, dest_p, dest_len, delim_ch, out_count_p);
    }

    int getline(
        jwcxx::buffer  *dest_bufp,
        int             delim_ch
    ) noexcept override {
        return _sbuf_rdtxt::getline(m_sbufp, dest_bufp, delim_ch);
    }

    // output_stream_only_iface
    int write(
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_wr::write(m_sbufp, src_p, count, out_count_p);
    }

    int write_at(
        jw_uoff_t   uoffset,
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_wr::write_at(m_sbufp, uoffset, src_p, count, out_count_p);
    }

    int seek_wpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept override {
        return _sbuf_wr::seek_wpos(m_sbufp, offset, origin, out_uoffset_p);
    }

    int truncate(
        jw_size_t   length,
        jw_size_t  *out_length_p
    ) noexcept override {
        return _sbuf_wr::truncate(m_sbufp, length, out_length_p);
    }

    int flush() noexcept override {
        return _sbuf_wr::flush(m_sbufp);
    }

    int sync() noexcept override {
        return _sbuf_wr::sync(m_sbufp);
    }

    // text_ostrm_only_iface
    int putc(int ch) noexcept override {
        return _sbuf_wrtxt::putc(m_sbufp, ch);
    }

    int _vprintf(
        const char *fmt,
        va_list     args
    ) noexcept override {
        return _sbuf_wrtxt::_vprintf(m_sbufp, fmt, args);
    }

    int printf(
        const char *fmt,
        ...
    ) noexcept override {
        va_list args;
        va_start(args, fmt);
        int ret = this->_vprintf(fmt, args);
        va_end(args);
        return ret;
    }
};

JWSTRM_EXPORT int create_input_stream(
    streambuf      *sbuf_p,
    input_stream  **out_istrm_pp
) JWSTRM_NOEXCEPT {
    if (!sbuf_p || !out_istrm_pp) return JWSTRM_EINVAL;
    *out_istrm_pp = ::new (std::nothrow) _input_stream_impl(sbuf_p);
    return (!*out_istrm_pp) ? JWSTRM_ENOMEM : JWSTRM_OK;
}

JWSTRM_EXPORT int create_output_stream(
    streambuf      *sbuf_p,
    output_stream **out_ostrm_pp
) JWSTRM_NOEXCEPT {
    if (!sbuf_p || !out_ostrm_pp) return JWSTRM_EINVAL;
    *out_ostrm_pp = ::new (std::nothrow) _output_stream_impl(sbuf_p);
    return (!*out_ostrm_pp) ? JWSTRM_ENOMEM : JWSTRM_OK;
}

JWSTRM_EXPORT int create_stream(
    streambuf  *sbuf_p,
    stream    **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!sbuf_p || !out_strm_pp) return JWSTRM_EINVAL;
    *out_strm_pp = ::new (std::nothrow) _stream_impl(sbuf_p);
    return (!*out_strm_pp) ? JWSTRM_ENOMEM : JWSTRM_OK;
}

using _istream_adaptor  = _text_istrm_adaptor<jwstrm::_input_stream_impl>;
using _ostream_adaptor  = _text_ostrm_adaptor<jwstrm::_output_stream_impl>;
using _stream_adaptor   = _text_strm_adaptor<jwstrm::_stream_impl>;

template<>
int _text_istrm_only_adaptor<_istream_adaptor>::
    getline(void *_this, jw_dynbuf_t *dest_bufp, int delim_ch) noexcept
{
    auto *strmp = static_cast<_istream_adaptor*>(_this);
    jwstrm_streambuf_t *sbufp = nullptr;
    JW_PANIC_IF(strmp->m_impl.get_storage(&sbufp));
    return _sbuf_rdtxt::_jw_c_dynbuf_getline(sbufp, dest_bufp, delim_ch);
}

template<>
int _text_istrm_only_adaptor<_stream_adaptor>::
    getline(void *_this, jw_dynbuf_t *dest_bufp, int delim_ch) noexcept
{
    auto *strmp = static_cast<_istream_adaptor*>(_this);
    jwstrm_streambuf_t *sbufp = nullptr;
    JW_PANIC_IF(strmp->m_impl.get_storage(&sbufp));
    return _sbuf_rdtxt::_jw_c_dynbuf_getline(sbufp, dest_bufp, delim_ch);
}

extern "C" {

JWSTRM_EXPORT int jwstrm_create_input_stream(
    jwstrm_streambuf_t         *sbuf_p,
    jwstrm_input_stream_t     **out_istm_pp
) JWSTRM_NOEXCEPT {
    if (!out_istm_pp) return JWSTRM_EINVAL;
    *out_istm_pp = ::new (std::nothrow) _istream_adaptor(sbuf_p);

    if (!*out_istm_pp) return JWSTRM_ENOMEM;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int jwstrm_create_output_stream(
    jwstrm_streambuf_t         *sbuf_p,
    jwstrm_output_stream_t    **out_ostm_pp
) JWSTRM_NOEXCEPT {
    if (!out_ostm_pp) return JWSTRM_EINVAL;
    *out_ostm_pp = ::new (std::nothrow) _ostream_adaptor(sbuf_p);

    if (!*out_ostm_pp) return JWSTRM_ENOMEM;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int jwstrm_create_stream(
    jwstrm_streambuf_t     *sbuf_p,
    jwstrm_stream_t       **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    *out_strm_pp = ::new (std::nothrow) _stream_adaptor(sbuf_p);

    if (!*out_strm_pp) return JWSTRM_ENOMEM;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int jwstrm_get_strmbuf_view(
    const jwstrm_streambuf_t   *sbufp,
    jw_strmbuf_view_t          *out_sbv_p
) JWSTRM_NOEXCEPT {
    if (!sbufp || !out_sbv_p) return JWSTRM_EINVAL;
    out_sbv_p->sb_wbufp = sbufp->wbase();
    out_sbv_p->sb_wpos  = sbufp->wpos() - sbufp->wbase();
    out_sbv_p->sb_wlen  = sbufp->wend() - sbufp->wbase();
    out_sbv_p->sb_rbufp = sbufp->rbase();
    out_sbv_p->sb_rpos  = sbufp->rpos() - sbufp->rbase();
    out_sbv_p->sb_rlen  = sbufp->rend() - sbufp->rbase();
    return JWSTRM_OK;
}

}

}

