#define _JW_FILEIO_IMPL
#define _FILE_OFFSET_BITS 64
#include <jw/fileio.h>
#include <jwstrm1/fdstrm.h>
#include <jwstrm1/fdstrm.hxx>
#include "_adaptor.hxx"

namespace jwstrm {

struct _fdstrm_impl : stream_iface {
private:
    jw_file_desc_t      m_fd            = JW_INVAL_FILENO;
    bool                m_is_fd_owned   = false;

public:
    bool is_open() const noexcept { return (m_fd != JW_INVAL_FILENO); }

    _fdstrm_impl(const char *filename, int oflag) noexcept :
        m_fd(jw_open_file(filename, oflag)), m_is_fd_owned(true) {}

    _fdstrm_impl(jw_file_desc_t fd) noexcept :
        m_fd(fd), m_is_fd_owned(false) {}

    ~_fdstrm_impl() noexcept override { 
        if (m_fd == JW_INVAL_FILENO) return;
        this->flush();
        this->sync();
        if (m_is_fd_owned)
            jw_close_file(m_fd);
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

    // _input_stream_only_iface
    int read(
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        jw_ssize_t nread = ::jw_read_full(m_fd, dest_p, count);
        if (nread < 0) return JWSTRM_EIO;
        if (out_count_p) *out_count_p = nread;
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
        return JWSTRM_OK;
    }

    // _output_stream_only_iface
    int write(
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        jw_ssize_t nread = ::jw_write_full(m_fd, src_p, count);
        if (nread < 0) return JWSTRM_EIO;
        if (out_count_p) *out_count_p = nread;
        return JWSTRM_OK;
    }

    int write_at(
        jw_uoff_t   uoffset,
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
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
        jw_off_t _off = lseek(m_fd, offset, origin);
        if (_off < 0L) return JWSTRM_EINVAL;
        if (out_uoffset_p) *out_uoffset_p = _off;
        return JWSTRM_OK;
    }

    int truncate(
        jw_size_t   length,
        jw_size_t  *out_length_p
    ) noexcept override {
        if (ftruncate(m_fd, length) < 0) return JWSTRM_EIO;
        if (out_length_p) *out_length_p = length;
        return JWSTRM_OK;
    }

    int flush() noexcept override {
        return JWSTRM_OK;
    }

    int sync() noexcept override {
        return jw_fsync(m_fd);
    }

};

static _fdstrm_impl s_stdin_fdstrm(STDIN_FILENO);
static _fdstrm_impl s_stdout_fdstrm(STDOUT_FILENO);
static _fdstrm_impl s_stderr_fdstrm(STDERR_FILENO);

JWSTRM_EXPORT stream_iface *_g_stdin_fdstrm_p   = &s_stdin_fdstrm;
JWSTRM_EXPORT stream_iface *_g_stdout_fdstrm_p  = &s_stdout_fdstrm;
JWSTRM_EXPORT stream_iface *_g_stderr_fdstrm_p  = &s_stderr_fdstrm;

JWSTRM_EXPORT int open_fdstream(
    const char     *filename,
    int             oflag,
    fdstream      **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!filename || !out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) _fdstrm_impl(filename, oflag);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ENOMEM;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int open_fdstream(
    jw_file_desc_t      fd,
    fdstream          **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) _fdstrm_impl(fd);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ENOMEM;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

using _fdstrm_adaptor = _strm_adaptor<_fdstrm_impl>;

static _fdstrm_adaptor _jwfdstrm_stdin(STDIN_FILENO);
static _fdstrm_adaptor _jwfdstrm_stdout(STDOUT_FILENO);
static _fdstrm_adaptor _jwfdstrm_stderr(STDERR_FILENO);

extern "C" {
JWSTRM_EXPORT jwstrm_fdstrm_t *jwstrm_g_stdin_fdstrm_p = &_jwfdstrm_stdin;
JWSTRM_EXPORT jwstrm_fdstrm_t *jwstrm_g_stdout_fdstrm_p = &_jwfdstrm_stdout;
JWSTRM_EXPORT jwstrm_fdstrm_t *jwstrm_g_stderr_fdstrm_p = &_jwfdstrm_stderr;

JWSTRM_EXPORT int jwstrm_open_fdstrm(
    const char         *filename,
    int                 oflag,
    jwstrm_fdstrm_t   **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    *out_strm_pp = ::new (std::nothrow) _fdstrm_adaptor(filename, oflag);
    if (!*out_strm_pp) return JWSTRM_ENOMEM;
    return JWSTRM_OK;
}

JWSTRM_EXPORT int jwstrm_open_fdstrm_onfd(
    jw_file_desc_t      fd,
    jwstrm_fdstrm_t   **out_strm_pp
) JWSTRM_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    *out_strm_pp = ::new (std::nothrow) _fdstrm_adaptor(fd);
    if (!*out_strm_pp) return JWSTRM_ENOMEM;
    return JWSTRM_OK;
}


}


}