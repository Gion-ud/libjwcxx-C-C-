#include "_bufstrm.hxx"

namespace jwstrm {

namespace _sbuf_rdtxt {
int getc(streambuf *sbufp) noexcept {
    if (sbufp->rpos() >= sbufp->rend()) return -1;
    int _ch = *sbufp->rpos();
    ++sbufp->_get_storage()->sb_rpos_p;
    return _ch;
}

int peek(
    streambuf      *sbufp,
    const char    **out_rembuf_pp,
    jw_size_t      *out_remlen_p
) noexcept {
    if (!out_rembuf_pp || !out_remlen_p) return JWSTRM_EINVAL;
    if (sbufp->rpos() >= sbufp->rend()) {
        *out_rembuf_pp  = nullptr;
        *out_remlen_p   = 0UL;
        return JWSTRM_OK;
    }
    *out_rembuf_pp  = sbufp->rpos();
    *out_remlen_p   = sbufp->rend() - sbufp->rpos();
    return JWSTRM_OK;
}

int readln(
    streambuf  *sbufp,
    char       *dest_p,
    jw_size_t   dest_len,
    int         delim_ch,
    jw_size_t  *out_count_p
) noexcept {
    if (!dest_p || !dest_len || delim_ch == -1)
        return JWSTRM_EINVAL;

    if (sbufp->rpos() >= sbufp->rend()) {
        if (out_count_p) *out_count_p = 0UL;
        return JWSTRM_OK;
    }

    auto *_end_p = (const jw_char*)memchr(
        sbufp->rpos(),
        delim_ch,
        sbufp->rend() - sbufp->rpos()
    );

    if (!_end_p) _end_p = sbufp->rend();
    jw_size_t _nread = (jw_size_t)(_end_p - sbufp->rpos());
    if (dest_len - 1 < _nread) _nread = dest_len - 1;

    memcpy(dest_p, sbufp->rpos(), _nread);
    dest_p[dest_len - 1] = '\0';

    sbufp->_get_storage()->sb_rpos_p += _nread;
    if (sbufp->rpos() < sbufp->rend())
        ++sbufp->_get_storage()->sb_rpos_p;

    if (out_count_p) *out_count_p = _nread;
    return JWSTRM_OK;
}

int getline(
    streambuf      *sbufp,
    jwcxx::buffer  *dest_bufp,
    int             delim_ch
) noexcept {
    if (!dest_bufp || delim_ch == -1) return -JWSTRM_EINVAL;
    dest_bufp->reset();
    if (sbufp->rpos() >= sbufp->rend()) return 0;

    auto *_end_p = (const jw_char*)memchr(
        sbufp->rpos(),
        delim_ch,
        sbufp->rend() - sbufp->rpos()
    );
    if (!_end_p) _end_p = sbufp->rend();
    jw_size_t _nread = (jw_size_t)(_end_p - sbufp->rpos());

    if (!dest_bufp->truncate(_nread + 1)) return -JWSTRM_ENOMEM;
    dest_bufp->truncate(_nread);
    memcpy(dest_bufp->data(), sbufp->rpos(), _nread);
    dest_bufp->data()[_nread] = '\0';

    sbufp->_get_storage()->sb_rpos_p += _nread;
    if (sbufp->rpos() < sbufp->rend())
        ++sbufp->_get_storage()->sb_rpos_p;

    return (int)_nread;
}

int _jw_c_dynbuf_getline(
    streambuf      *sbufp,
    jw_dynbuf_t    *dest_bufp,
    int             delim_ch
) noexcept {
    if (!dest_bufp || delim_ch == -1) return -JWSTRM_EINVAL;
    jw_dynbuf_reset(dest_bufp);
    if (sbufp->rpos() >= sbufp->rend()) return 0;

    auto *_end_p = (const jw_char*)memchr(
        sbufp->rpos(),
        delim_ch,
        sbufp->rend() - sbufp->rpos()
    );
    if (!_end_p) _end_p = sbufp->rend();
    jw_size_t _nread = (jw_size_t)(_end_p - sbufp->rpos());

    if (jw_dynbuf_truncate(dest_bufp, _nread + 1)) return -JWSTRM_ENOMEM;
    jw_dynbuf_truncate(dest_bufp, _nread);
    memcpy(dest_bufp->b_data, sbufp->rpos(), _nread);
    dest_bufp->b_data[_nread] = '\0';

    sbufp->_get_storage()->sb_rpos_p += _nread;
    if (sbufp->rpos() < sbufp->rend())
        ++sbufp->_get_storage()->sb_rpos_p;

    return (int)_nread;
}

}

namespace _sbuf_wrtxt {
int putc(streambuf *sbufp, int ch) noexcept {
    if (ch == -1) return -1;
    if (sbufp->wpos() >= sbufp->wend()) {
        jw_off_t new_bufsz = sbufp->wend() - sbufp->wbase() + 1;
        if (!sbufp->wrbuf_trunc(new_bufsz)) return -1;
    }
    memcpy(sbufp->wpos(), &ch, 1);
    ++sbufp->_get_storage()->sb_wpos_p;
    return ch;
}

int _vprintf(
    streambuf  *sbufp,
    const char *fmt,
    va_list     args
) noexcept {
    va_list args1;
    va_copy(args1, args);

    jw_int len = vsnprintf(NULL, 0UL, fmt, args1);
    va_end(args1);
    if (len < 0) return len;

    jw_off_t off = sbufp->wpos() - sbufp->wbase();
    jw_size_t new_buflen = off + len + 1;

    if (sbufp->wbase() + new_buflen > sbufp->wend()) {
        if (!sbufp->wrbuf_trunc(new_buflen)) return -1;
    }

    int ret = vsnprintf(sbufp->wpos(), len + 1, fmt, args);
    sbufp->_get_storage()->sb_wpos_p += len;

    return ret;
}

}

}