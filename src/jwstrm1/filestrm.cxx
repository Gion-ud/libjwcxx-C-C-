#define _JW_FILEIO_IMPL
#define _FILE_OFFSET_BITS 64
#include <jw/fileio.h>
#include <jw/array.h>
#include <jwstrm1/fstream.hxx>
#include <jwcxx/buffer.hxx>
#include "_adaptor.hxx"

namespace jwstrm {

struct _ifstrm_impl : text_istrm_iface {
    jw_char        *m_bufp      = nullptr;
    jw_size_t       m_bufpos    = 0UL;
    jw_size_t       m_buflen    = 0UL;
    jw_size_t       m_bufsz     = 0UL;
    jw_file_desc_t  m_fd        = JW_INVAL_FILENO;

    static constexpr size_t BUFSIZE = 32UL;
    bool is_open() const noexcept { return (m_fd != JW_INVAL_FILENO && m_bufp); }

    _ifstrm_impl(const char *filename, int oflag) noexcept :
        m_fd(jw_open_file(filename, oflag))
    {
        if (m_fd == JW_INVAL_FILENO) return;
        m_bufp = jw_array_new(jw_char, BUFSIZE);
        if (!m_bufp) return;
        m_bufsz = BUFSIZE;
    }

    _ifstrm_impl(jw_file_desc_t fd) noexcept : m_fd(::dup(fd)) {
        if (m_fd == JW_INVAL_FILENO) return;
        m_bufp = jw_array_new(jw_char, BUFSIZE);
        if (!m_bufp) return;
        m_bufsz = BUFSIZE;
    }

    ~_ifstrm_impl() noexcept override {
        if (m_fd != JW_INVAL_FILENO)
            jw_close_file(m_fd);

        jw_array_free(m_bufp, m_bufsz);
    }

    // _stream_common_iface
    int close() noexcept override {
        ::delete this;
        return JWSTRM_OK;
    }

    int get_storage(
        streambuf **out_storage_pp
    ) const noexcept override {
        (void)out_storage_pp;
        return JWSTRM_ENOTSUP;
    }

    int _fill() noexcept {
        m_bufpos = 0UL;
        m_buflen = 0UL;
        jw_ssize_t _nread = 0L;

        do {
            _nread = ::read(m_fd, m_bufp, m_bufsz);
        } while (_nread < 0L && errno == EINTR);
 
        if (_nread < 0) return JWSTRM_EIO;
        m_buflen = (jw_size_t)_nread;
        return 0;
    }

    // _input_stream_only_iface
    int read(
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        jw_size_t _nread_total = 0UL;
        auto *_dest_p = (jw_char*)dest_p;
    
        while (_nread_total < count) {
            if (m_bufpos == m_buflen) {
                if (this->_fill() < 0) return JWSTRM_EIO;
                if (!m_buflen) break;
            }
    
            jw_size_t _nread_rem = count - _nread_total;
            jw_size_t _navail = m_buflen - m_bufpos;
            jw_size_t _ncopy = (_nread_rem > _navail) ? _navail : _nread_rem;

            memcpy(_dest_p + _nread_total, m_bufp + m_bufpos, _ncopy);
            m_bufpos += _ncopy;
            _nread_total += _ncopy;
        }

        if (out_count_p) *out_count_p = _nread_total;
        return JWSTRM_OK;
    }

    int read_at(
        jw_uoff_t   uoffset,
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        jw_off_t _fpos = lseek(m_fd, 0, SEEK_CUR);
        if (lseek(m_fd, uoffset, SEEK_SET) != (jw_off_t)uoffset)
            return JWSTRM_EINVAL;

        jw_ssize_t nread = ::jw_read_full(m_fd, dest_p, count);
        lseek(m_fd, _fpos, SEEK_SET);
        if (nread < 0L) return JWSTRM_EIO;
        if (out_count_p) *out_count_p = nread;
        return JWSTRM_OK;
    }

    int seek_rpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept override {
        jw_off_t _off = lseek(m_fd, offset, origin);
        if (_off < 0L) return JWSTRM_EINVAL;
        if (out_uoffset_p) *out_uoffset_p = _off;

        m_bufpos = 0UL;
        m_buflen = 0UL;
        return JWSTRM_OK;
    }

    // _text_istrm_only_iface
    int getc() noexcept override {
        if (m_bufpos == m_buflen) {
            if (this->_fill() < 0 || !m_buflen) return -1;
        }
        return m_bufp[m_bufpos++];
    }

    int peek(
        const char    **out_rembuf_pp,
        jw_size_t      *out_remlen_p
    ) noexcept override {
        if (!out_rembuf_pp || !out_remlen_p)
            return JWSTRM_EINVAL;

        *out_rembuf_pp = m_bufp + m_bufpos;
        *out_remlen_p = m_buflen - m_bufpos;

        return JWSTRM_ENOTSUP;
    }

    int readln(
        char       *dest_p,
        jw_size_t   dest_len,
        int         delim_ch,
        jw_size_t  *out_count_p
    ) noexcept override {
        if (!dest_p || !dest_len) return JWSTRM_EINVAL;       

        jw_size_t _nread_total = 0UL;
        while (_nread_total < dest_len - 1) {
            if (m_bufpos == m_buflen) {
                if (this->_fill() < 0) return JWSTRM_EIO;
                if (!m_buflen) break;
            }

            jw_size_t _navail = m_buflen - m_bufpos;
            jw_size_t _nread_rem = (dest_len - 1) - _nread_total;

            auto *_delim_p =
                (jw_char *)memchr(m_bufp + m_bufpos, delim_ch, _navail);

            if (_delim_p) {
                jw_uoff_t _delim_off = (jw_uoff_t)(_delim_p - (m_bufp + m_bufpos));
                jw_size_t _ncopy =
                    (_delim_off + 1 > _nread_rem) ? _nread_rem : _delim_off + 1;
    
                memcpy(dest_p + _nread_total, m_bufp + m_bufpos, _ncopy);
    
                _nread_total += _ncopy;
                m_bufpos += _ncopy;
                break;
            } else {
                jw_size_t _ncopy = (_navail > _nread_rem) ? _nread_rem : _navail;
                memcpy(dest_p + _nread_total, m_bufp + m_bufpos, _ncopy);
        
                _nread_total += _ncopy;
                m_bufpos += _ncopy;
            }
        }

        dest_p[_nread_total] = '\0';
        if (out_count_p) *out_count_p = _nread_total;
        return JWSTRM_OK;
    }

    int getline(
        jwcxx::buffer  *dest_bufp,
        int             delim_ch
    ) noexcept override {
        if (!dest_bufp) return -JWSTRM_EINVAL;
        dest_bufp->reset();

        jw_size_t _nread_total = 0UL;
        while (true) {
            if (m_bufpos == m_buflen) {
                if (this->_fill() < 0) return -JWSTRM_EIO;
                if (!m_buflen) break;
            }

            jw_size_t _navail = m_buflen - m_bufpos;
            auto *_delim_p =
                (jw_char *)memchr(m_bufp + m_bufpos, delim_ch, _navail);

            if (_delim_p) {
                jw_uoff_t _delim_off = (jw_uoff_t)(_delim_p - (m_bufp + m_bufpos));
                jw_size_t _ncopy = _delim_off + 1;
        
                if (!dest_bufp->truncate(_nread_total + _ncopy))
                    return -JWSTRM_ENOMEM;

                memcpy(
                    dest_bufp->data() + _nread_total,
                    m_bufp + m_bufpos,
                    _ncopy
                );

                _nread_total += _ncopy;
                m_bufpos += _ncopy;
                break;
            } else {
                if (!dest_bufp->truncate(_nread_total + _navail))
                    return -JWSTRM_ENOMEM;

                memcpy(
                    dest_bufp->data() + _nread_total,
                    m_bufp + m_bufpos,
                    _navail
                );

                _nread_total += _navail;
                m_bufpos += _navail;
            }
        }

        return (int)_nread_total;
    }
};

struct _ofstrm_impl : text_ostrm_iface {
    jw_char        *m_bufp      = nullptr;
    jw_size_t       m_buflen    = 0UL;
    jw_size_t       m_bufsz     = 0UL;
    jw_file_desc_t  m_fd        = JW_INVAL_FILENO;
    jwcxx::dynbuf   m_fmtbuf    = {};

    static constexpr size_t BUFSIZE = 32UL;
    bool is_open() const noexcept { return (m_fd != JW_INVAL_FILENO && m_bufp); }

    _ofstrm_impl(const char *filename, int oflag) noexcept :
        m_fd(jw_open_file(filename, oflag))
    {
        if (m_fd == JW_INVAL_FILENO) return;
        m_bufp = jw_array_new(jw_char, BUFSIZE);
        if (!m_bufp) return;
        m_bufsz = BUFSIZE;
    }

    _ofstrm_impl(jw_file_desc_t fd) noexcept : m_fd(::dup(fd)) {
        if (m_fd == JW_INVAL_FILENO) return;
        m_bufp = jw_array_new(jw_char, BUFSIZE);
        if (!m_bufp) return;
        m_bufsz = BUFSIZE;
    }

    ~_ofstrm_impl() noexcept override {
        this->flush();
        this->sync();
        if (m_fd != JW_INVAL_FILENO)
            jw_close_file(m_fd);

        jw_array_free(m_bufp, m_bufsz);
    }

    // _stream_common_iface
    int close() noexcept override {
        ::delete this;
        return JWSTRM_OK;
    }

    int get_storage(
        streambuf **out_storage_pp
    ) const noexcept override {
        (void)out_storage_pp;
        return JWSTRM_ENOTSUP;
    }

    bool _flush() noexcept {
        jw_ssize_t _nwritten = ::jw_write_full(m_fd, m_bufp, m_buflen);
        if (_nwritten < 0) return false;
        m_buflen -=_nwritten;
        return true;
    }

    void _reset_buf() noexcept {
        m_buflen = 0UL;
    }

    // _output_stream_iface
    int write(
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        auto *_src_p = (const char *)src_p;

        jw_size_t _nwritten = 0UL;
        while (_nwritten < count) {
            if (m_buflen == m_bufsz) {
                if (!this->_flush() || m_buflen)
                    return JWSTRM_EIO;
            }

            jw_size_t _nbytes_rem = count - _nwritten;
            jw_size_t _navail = m_bufsz - m_buflen;
            jw_size_t _ncopy = (_nbytes_rem > _navail) ? _navail : _nbytes_rem;

            memcpy(m_bufp + m_buflen, _src_p + _nwritten, _ncopy);
            _nwritten += _ncopy;
            m_buflen += _ncopy;
        }

        if (out_count_p) *out_count_p = _nwritten;
        return JWSTRM_OK;
    }

    int write_at(
        jw_uoff_t   uoffset,
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        if (!this->_flush()) return JWSTRM_EIO;

        jw_off_t _fpos = lseek(m_fd, 0, SEEK_CUR);
        if (lseek(m_fd, uoffset, SEEK_SET) != (jw_off_t)uoffset)
            return JWSTRM_EINVAL;

        jw_ssize_t nread = ::jw_write_full(m_fd, src_p, count);
        lseek(m_fd, _fpos, SEEK_SET);
        if (nread < 0L) return JWSTRM_EIO;
        if (out_count_p) *out_count_p = nread;
        return JWSTRM_OK;
    }

    int seek_wpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept override {
        if (!this->_flush()) return JWSTRM_EIO;
        jw_off_t _off = lseek(m_fd, offset, origin);
        if (_off < 0L) return JWSTRM_EINVAL;
        if (out_uoffset_p) *out_uoffset_p = _off;
        return JWSTRM_OK;
    }

    int truncate(
        jw_size_t   length,
        jw_size_t  *out_length_p
    ) noexcept override {
        if (!this->_flush()) return JWSTRM_EIO;
        if (ftruncate(m_fd, length) < 0) return JWSTRM_EIO;
        if (out_length_p) *out_length_p = length;
        return JWSTRM_OK;
    }

    int flush() noexcept override {
        return (!this->_flush()) ? JWSTRM_EIO : JWSTRM_OK;
    }

    int sync() noexcept override {
        return jw_fsync(m_fd);
    }

    // _text_ostrm_only_iface
    int putc(int ch) noexcept override {
        if (m_buflen == m_bufsz) {
            if (!this->_flush() || m_buflen)
                return -1;
        }
        m_bufp[m_buflen++] = ch;
        return ch;
    }

    int _vprintf(
        const char *fmt,
        va_list     args
    ) noexcept override {
        m_fmtbuf.reset();
        int ret = m_fmtbuf._buf_vprintf(fmt, args);
        if (ret < 0) return -1;

        jw_size_t nwritten = 0UL;
        ret = this->write(m_fmtbuf.data(), ret, &nwritten);
        if (ret) return -1;

        return (int)nwritten;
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

static _ifstrm_impl s_stdin_ifstrm(STDIN_FILENO);
static _ofstrm_impl s_stdout_ofstrm(STDOUT_FILENO);
static _ofstrm_impl s_stderr_ofstrm(STDERR_FILENO);

JWSTRM_EXPORT text_istrm_iface  *_g_stdin_ifstrm_p   = &s_stdin_ifstrm;
JWSTRM_EXPORT text_ostrm_iface  *_g_stdout_ofstrm_p  = &s_stdout_ofstrm;
JWSTRM_EXPORT text_ostrm_iface  *_g_stderr_ofstrm_p  = &s_stderr_ofstrm;

JWSTRM_EXPORT int open_ifstream(
    const char         *filename,
    int                 oflag,
    text_istrm_iface  **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!filename || !out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) _ifstrm_impl(filename, oflag);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int open_ifstream(
    jw_file_desc_t      fd,
    text_istrm_iface  **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) _ifstrm_impl(fd);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int open_ofstream(
    const char         *filename,
    int                 oflag,
    text_ostrm_iface  **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!filename || !out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) _ofstrm_impl(filename, oflag);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int open_ofstream(
    jw_file_desc_t      fd,
    text_ostrm_iface  **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) _ofstrm_impl(fd);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

using _ifstrm_adaptor = _text_istrm_adaptor<_ifstrm_impl>;
using _ofstrm_adaptor = _text_ostrm_adaptor<_ofstrm_impl>;

template<>
int _text_istrm_only_adaptor<_ifstrm_adaptor>::
getline(
    void           *_this,
    jw_dynbuf_t    *dest_bufp,
    int             delim_ch
) noexcept {
    auto *strmp = &static_cast<_ifstrm_adaptor*>(_this)->m_impl;

    if (!dest_bufp) return -JWSTRM_EINVAL;

    jw_dynbuf_reset(dest_bufp);

    jw_size_t _nread_total = 0UL;
    while (true) {
        if (strmp->m_bufpos == strmp->m_buflen) {
            if (strmp->_fill() < 0) return -JWSTRM_EIO;
            if (!strmp->m_buflen) break;
        }

        jw_size_t _navail = strmp->m_buflen - strmp->m_bufpos;
        auto *_delim_p =
            (jw_char *)memchr(strmp->m_bufp + strmp->m_bufpos, delim_ch, _navail);

        if (_delim_p) {
            jw_uoff_t _delim_off = (jw_uoff_t)(_delim_p - (strmp->m_bufp + strmp->m_bufpos));
            jw_size_t _ncopy = _delim_off + 1;
    
            if (jw_dynbuf_truncate(dest_bufp, _nread_total + _ncopy))
                return -JWSTRM_ENOMEM;

            memcpy(
                dest_bufp->b_data + _nread_total,
                strmp->m_bufp + strmp->m_bufpos,
                _ncopy
            );

            _nread_total += _ncopy;
            strmp->m_bufpos += _ncopy;
            break;
        } else {
            if (jw_dynbuf_truncate(dest_bufp, _nread_total + _navail))
                return -JWSTRM_ENOMEM;

            memcpy(
                dest_bufp->b_data + _nread_total,
                strmp->m_bufp + strmp->m_bufpos,
                _navail
            );

            _nread_total += _navail;
            strmp->m_bufpos += _navail;
        }
    }

    return (int)_nread_total;
}

static _ifstrm_adaptor _g_stdin_ifstrm_adaptor(STDIN_FILENO);
static _ofstrm_adaptor _g_stdout_ofstrm_adaptor(STDOUT_FILENO);
static _ofstrm_adaptor _g_stderr_ofstrm_adaptor(STDOUT_FILENO);

extern "C" {
JWSTRM_EXPORT jw_text_istream_iface_t *jwstrm_g_stdin_ifstrm_p  = &_g_stdin_ifstrm_adaptor;
JWSTRM_EXPORT jw_text_ostream_iface_t *jwstrm_g_stdout_ofstrm_p = &_g_stdout_ofstrm_adaptor;
JWSTRM_EXPORT jw_text_ostream_iface_t *jwstrm_g_stderr_ofstrm_p = &_g_stderr_ofstrm_adaptor;

JWSTRM_EXPORT int jwstrm_open_ifstream(
    const char                 *filename,
    int                         oflag,
    jw_text_istream_iface_t   **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!filename || !out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) _ifstrm_adaptor(filename, oflag);
    if (!strm_p || !strm_p->m_impl.is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int jwstrm_open_ifstream_fd(
    jw_file_desc_t              fd,
    jw_text_istream_iface_t   **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) _ifstrm_adaptor(fd);
    if (!strm_p || !strm_p->m_impl.is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int jwstrm_open_ofstream(
    const char                 *filename,
    int                         oflag,
    jw_text_ostream_iface_t   **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!filename || !out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) _ofstrm_adaptor(filename, oflag);
    if (!strm_p || !strm_p->m_impl.is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int jwstrm_open_ofstream_fd(
    jw_file_desc_t              fd,
    jw_text_ostream_iface_t   **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) _ofstrm_adaptor(fd);
    if (!strm_p || !strm_p->m_impl.is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

}


}