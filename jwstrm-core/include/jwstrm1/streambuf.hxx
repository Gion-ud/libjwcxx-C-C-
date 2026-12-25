#pragma once

#include <jwstrm1/types.h>
#include <jwcxx/bufview.hxx>

namespace jwstrm {

struct streambuf : protected jw_strmbuf_t {
    using view = jw_strmbuf_view_t;
//  typedef bool (*sbuf_trunc_fn)(jw_strmbuf_t *, jw_uoff_t);
protected:
    streambuf() noexcept : jw_strmbuf_t() {}
public:
    virtual ~streambuf() noexcept = default;
    virtual bool wrbuf_trunc(jw_uoff_t length) noexcept = 0;

    streambuf(const streambuf &) = delete;
    streambuf &operator=(const streambuf &) = delete;

    jw_strmbuf_t *_get_storage() noexcept { return this; }

    jw_char *wbase() noexcept { return this->sb_wbase_p; }
    jw_char *wpos() noexcept { return this->sb_wpos_p; }
    jw_char *wend() noexcept { return this->sb_wend_p; }
    const jw_char *wbase() const noexcept { return this->sb_wbase_p; }
    const jw_char *wpos() const noexcept { return this->sb_wpos_p; }
    const jw_char *wend() const noexcept { return this->sb_wend_p; }
    const jw_char *rbase() const noexcept { return this->sb_rbase_p; }
    const jw_char *rpos() const noexcept { return this->sb_rpos_p; }
    const jw_char *rend() const noexcept { return this->sb_rend_p; }

    void set_wrbuf(
        jw_char    *base_p,
        jw_char    *pos_p,
        jw_char    *end_p
    ) noexcept {
        this->sb_wbase_p    = base_p;
        this->sb_wpos_p     = pos_p;
        this->sb_wend_p     = end_p;
    }
    void set_rdbuf(
        const jw_char  *base_p,
        const jw_char  *pos_p,
        const jw_char  *end_p
    ) noexcept {
        this->sb_rbase_p    = base_p;
        this->sb_rpos_p     = pos_p;
        this->sb_rend_p     = end_p;
    }

    bool get_view(jw_strmbuf_view_t *out_sbv_p) noexcept {
        if (!out_sbv_p) return false;
        out_sbv_p->sb_wbufp = this->wbase();
        out_sbv_p->sb_wpos  = this->wpos() - this->wbase();
        out_sbv_p->sb_wlen  = this->wend() - this->wbase();
        out_sbv_p->sb_rbufp = this->rbase();
        out_sbv_p->sb_rpos  = this->rpos() - this->rbase();
        out_sbv_p->sb_rlen  = this->rend() - this->rbase();
        return true;
    }
};


JWSTRM_EXPORT streambuf *create_dyn_streambuf() JWSTRM_NOEXCEPT;

JWSTRM_EXPORT streambuf *
    create_dyn_streambuf(const jw_char *bufp, jw_size_t bufsz) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT streambuf *
    create_fixed_streambuf(const jw_char *bufp, jw_size_t bufsz) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT streambuf *
    create_fixed_streambuf(jw_char *bufp, jw_size_t bufsz) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT streambuf *
    create_mmap_streambuf(
        jw_size_t   size,
        int         prot,
        int         flags,
        int         fd
    ) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT void
    destroy_streambuf(streambuf *sbufp) JWSTRM_NOEXCEPT;

}

#ifndef JWSTRM_PURE_INTERFACE
#include <jwstrm1/_priv/streambuf.hxx>
#endif