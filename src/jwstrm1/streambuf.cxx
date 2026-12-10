#include <jwstrm1/streambuf.hxx>
#include <jwstrm1/_priv/streambuf.hxx>
#include <jwstrm1/stream.h>
#include <jw/array.h>
#include <jw/panic.h>
#include <sys/mman.h>
#include <stdarg.h>
#include <new>


namespace jwstrm {

// fixed_streambuf
fixed_streambuf::fixed_streambuf() noexcept : streambuf() {}

fixed_streambuf::fixed_streambuf(jw_char *bufp, jw_size_t bufsz) noexcept :
    streambuf()
{
    this->set_wrbuf(bufp, bufp, bufp + bufsz);
}

fixed_streambuf::fixed_streambuf(
    const jw_char  *bufp,
    jw_size_t       bufsz
) noexcept : streambuf() {
    this->set_rdbuf(bufp, bufp, bufp + bufsz);
}

fixed_streambuf::~fixed_streambuf() noexcept = default;
bool fixed_streambuf::wrbuf_trunc(jw_size_t new_len) noexcept {
    (void) new_len;
    return false;
}

// dyn_streambuf
dyn_streambuf::dyn_streambuf() noexcept : streambuf() {
    this->set_rdbuf(nullptr, nullptr, nullptr);
    this->set_wrbuf(nullptr, nullptr, nullptr);
}

dyn_streambuf::dyn_streambuf(
    const jw_char  *bufp,
    jw_size_t       bufsz
) noexcept : streambuf() {
    this->set_rdbuf(bufp, bufp, bufp + bufsz);
}

dyn_streambuf::~dyn_streambuf() noexcept {
    jw_array_free(m_bufp, m_bufsz);
}

bool dyn_streambuf::wrbuf_trunc(jw_size_t new_len) noexcept {

    jw_size_t wpos = (jw_size_t)(this->wpos() - this->wbase());
    jw_size_t rpos = (jw_size_t)(this->rpos() - this->rbase());
    jw_size_t wlen = (jw_size_t)(this->wend() - this->wbase());

    if (wpos > new_len) wpos = new_len;
    if (rpos > new_len) rpos = new_len;

    jw_char *bufp = m_bufp;
    if (new_len > m_bufsz) {
        bufp = jw_array_new(jw_char, new_len);
        if (!bufp) return false;
    
        jw_size_t ncopy = (wlen > new_len) ? new_len : wlen;
        jw_array_copy(bufp, m_bufp, ncopy);
        jw_array_free(m_bufp, m_bufsz);

        m_bufp  = bufp;
        m_bufsz = new_len;
    }

    m_buflen = new_len;

    this->set_wrbuf(bufp, bufp + wpos, bufp + new_len);
    this->set_rdbuf(bufp, bufp + rpos, bufp + new_len);

    return true;
}

// mmap_streambuf

mmap_streambuf::mmap_streambuf(
    jw_size_t   size,
    int         prot,
    int         flags,
    int         fd
) noexcept {
    void *addr = ::mmap(nullptr, size, prot, flags, fd, 0UL);
    if (addr == MAP_FAILED) return;

    m_addr = addr;
    m_size = size;

    auto *base_p = (jw_char*)m_addr;
    this->set_rdbuf(base_p, base_p, base_p + m_size);
    this->set_wrbuf(base_p, base_p, base_p + m_size);
}

mmap_streambuf::~mmap_streambuf() noexcept {
    if (m_addr) ::munmap(m_addr, m_size);
}

bool mmap_streambuf::wrbuf_trunc(jw_uoff_t length) noexcept {
    (void)length;
    return false;
}



JWSTRM_EXPORT streambuf *
create_dyn_streambuf() JWSTRM_NOEXCEPT {
    return ::new (std::nothrow) dyn_streambuf();
}

JWSTRM_EXPORT streambuf *
create_dyn_streambuf(const jw_char *bufp, jw_size_t bufsz) JWSTRM_NOEXCEPT {
    return ::new (std::nothrow) dyn_streambuf(bufp, bufsz);
}

JWSTRM_EXPORT streambuf *
create_fixed_streambuf(const jw_char *bufp, jw_size_t bufsz) JWSTRM_NOEXCEPT {
    return ::new (std::nothrow) fixed_streambuf(bufp, bufsz);
}

JWSTRM_EXPORT streambuf *
create_fixed_streambuf(jw_char *bufp, jw_size_t bufsz) JWSTRM_NOEXCEPT {
    return ::new (std::nothrow) fixed_streambuf(bufp, bufsz);
}

JWSTRM_EXPORT streambuf *
create_mmap_streambuf(
    jw_size_t   size,
    int         prot,
    int         flags,
    int         fd
) JWSTRM_NOEXCEPT {
    return ::new (std::nothrow) mmap_streambuf(size, prot, flags, fd);
}

JWSTRM_EXPORT void destroy_streambuf(streambuf *sbufp) JWSTRM_NOEXCEPT {
    ::delete sbufp;
}


extern "C" {

JWSTRM_EXPORT jwstrm_streambuf_t *
jwstrm_create_strmbuf(
    const jw_char  *rbase_p,
    const jw_char  *rend_p,
    jw_char        *wbase_p,
    jw_char        *wend_p
) JWSTRM_NOEXCEPT {
    auto *out_sbufp = ::new (std::nothrow) fixed_streambuf();
    if (!out_sbufp) return nullptr;
    out_sbufp->set_rdbuf(rbase_p, rbase_p, rend_p);
    out_sbufp->set_wrbuf(wbase_p, wbase_p, wend_p);
    return out_sbufp;
}

JWSTRM_EXPORT jwstrm_streambuf_t *
jwstrm_create_mmap_strmbuf(
    jw_size_t   size,
    int         prot,
    int         flags,
    int         fd
) JWSTRM_NOEXCEPT {
    return ::new (std::nothrow) mmap_streambuf(size, prot, flags, fd);
}

JWSTRM_EXPORT jwstrm_streambuf_t *
jwstrm_create_dynstrmbuf() JWSTRM_NOEXCEPT {
    return ::new (std::nothrow) dyn_streambuf();
}

JWSTRM_EXPORT void
jwstrm_destroy_strmbuf(jwstrm_streambuf_t *sbufp) JWSTRM_NOEXCEPT {
    ::delete sbufp;
}

}


namespace _sbuf_rd {

int read(
    streambuf  *sbufp,
    void       *dest_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
) noexcept {
    auto rem = sbufp->rend() - sbufp->rpos();
    if (rem < 0L) {
        if (out_count_p) *out_count_p = 0UL;
        return JWSTRM_OK;
    }

    jw_size_t nread = ((jw_size_t)rem < count) ? (jw_size_t)rem : count;
    memcpy(dest_p, sbufp->rpos(), nread);
    sbufp->_get_storage()->sb_rpos_p += nread;
    if (out_count_p) *out_count_p = nread;

    return JWSTRM_OK;
}

int read_at(
    streambuf  *sbufp,
    jw_uoff_t   uoffset,
    void       *dest_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
) noexcept {
    if (!dest_p) return JWSTRM_EINVAL;

    auto *src_p = sbufp->rbase() + uoffset;
    if (src_p > sbufp->rend()) return JWSTRM_EINVAL;

    auto rem = sbufp->rend() - src_p;
    jw_size_t readc = ((jw_size_t)rem < count) ? (jw_size_t)rem : count;

    memcpy(dest_p, src_p, readc);
    if (out_count_p) *out_count_p = readc;

    return JWSTRM_OK;
}

int seek_rpos(
    streambuf  *sbufp,
    jw_off_t    offset,
    int         origin,
    jw_uoff_t  *out_uoffset_p
) noexcept {
    const jw_char *new_rpos_p = nullptr;

    switch (origin) {
        case JWSTRM_SEEK_SET:
            new_rpos_p = sbufp->rbase() + offset;
            break;
        case JWSTRM_SEEK_CUR:
            new_rpos_p = sbufp->rpos() + offset;
            break;
        case JWSTRM_SEEK_END:
            new_rpos_p = sbufp->rend() + offset;
            break;
        default:
            return JWSTRM_EINVAL;
    }

    if (new_rpos_p < sbufp->rbase()) return JWSTRM_EINVAL;
    if (new_rpos_p > sbufp->rend()) new_rpos_p = sbufp->rend();
    sbufp->_get_storage()->sb_rpos_p = new_rpos_p;

    if (out_uoffset_p)
        *out_uoffset_p = (jw_uoff_t)(sbufp->rpos() - sbufp->rbase());

    return JWSTRM_OK;
}

}

namespace _sbuf_wr {

int write(
    streambuf  *sbufp,
    const void *src_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
) noexcept {
    if (!src_p) return JWSTRM_EINVAL;

    if (sbufp->wpos() + count > sbufp->wend()) {
        auto old_sbufsz = (jw_size_t)(sbufp->wend() - sbufp->wbase());
        size_t new_sbufsz = old_sbufsz + count;
        if (!sbufp->wrbuf_trunc(new_sbufsz)) return JWSTRM_ENOMEM;
    }

    memcpy(sbufp->wpos(), src_p, count);
    if (out_count_p) *out_count_p = count;
    sbufp->_get_storage()->sb_wpos_p += count;


    return JWSTRM_OK;
}
int write_at(
    streambuf  *sbufp,
    jw_uoff_t   uoffset,
    const void *src_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
) noexcept {
    if (!src_p) return JWSTRM_EINVAL;

    if (sbufp->wbase() + uoffset + count > sbufp->wend()) {
        auto old_buflen = (jw_size_t)(sbufp->wend() - sbufp->wbase());
        size_t new_buflen = count + old_buflen;

        if (!sbufp->wrbuf_trunc(new_buflen)) return JWSTRM_ENOMEM;
    }
    memcpy(sbufp->wbase() + uoffset, src_p, count);
    if (out_count_p) *out_count_p = count;

    return JWSTRM_OK;
}
int seek_wpos(
    streambuf  *sbufp,
    jw_off_t    offset,
    int         origin,
    jw_uoff_t  *out_uoffset_p
) noexcept {
    jw_char *new_wpos_p = nullptr;

    switch (origin) {
        case JWSTRM_SEEK_SET:
            new_wpos_p = sbufp->wbase() + offset;
            break;
        case JWSTRM_SEEK_CUR:
            new_wpos_p = sbufp->wpos() + offset;
            break;
        case JWSTRM_SEEK_END:
            new_wpos_p = sbufp->wend() + offset;
            break;
        default:
            return JWSTRM_EINVAL;
    }

    if (new_wpos_p < sbufp->wbase()) return JWSTRM_EINVAL;
    if (new_wpos_p > sbufp->wend()) new_wpos_p = sbufp->wend();
    sbufp->_get_storage()->sb_wpos_p = new_wpos_p;

    if (out_uoffset_p)
        *out_uoffset_p = (jw_uoff_t)(sbufp->wpos() - sbufp->wbase());

    return JWSTRM_OK;
}
int truncate(
    streambuf  *sbufp,
    jw_size_t   length,
    jw_size_t  *out_length_p
) noexcept {
    if (!sbufp->wrbuf_trunc(length))
        return JWSTRM_ENOMEM;

    if (out_length_p)
        *out_length_p = sbufp->wend() - sbufp->wbase();

    return JWSTRM_OK;
}

int flush(streambuf *sbufp) noexcept {
    (void)sbufp;
    return JWSTRM_ENOTSUP;
}

int sync(streambuf *sbufp) noexcept {
    (void)sbufp;
    return JWSTRM_ENOTSUP;
}

}




}




