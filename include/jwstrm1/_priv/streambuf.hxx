#pragma once

#include <jwstrm1/types.h>
#include <jwcxx/bufview.hxx>
#include <jwstrm1/streambuf.hxx>

namespace jwstrm {

struct JWSTRM_EXPORT_CONCRETE fixed_streambuf : public streambuf {
public:
    fixed_streambuf() noexcept;
    fixed_streambuf(jw_char *bufp, jw_size_t bufsz) noexcept;
    fixed_streambuf(const jw_char *bufp, jw_size_t bufsz) noexcept;
    fixed_streambuf(const fixed_streambuf &) = delete;
    fixed_streambuf &operator=(const fixed_streambuf &) = delete;

    ~fixed_streambuf() noexcept override;
    bool wrbuf_trunc(jw_uoff_t length) noexcept override;
};

struct JWSTRM_EXPORT_CONCRETE dyn_streambuf : public streambuf {
private:
    jw_char    *m_bufp      = nullptr;
    jw_size_t   m_buflen    = 0UL;
    jw_size_t   m_bufsz     = 0UL;
public:
    dyn_streambuf() noexcept;
    dyn_streambuf(const jw_char *bufp, jw_size_t bufsz) noexcept;
    dyn_streambuf(const dyn_streambuf &) = delete;
    dyn_streambuf &operator=(const dyn_streambuf &) = delete;

    ~dyn_streambuf() noexcept override;
    bool wrbuf_trunc(jw_uoff_t length) noexcept override;
};

struct JWSTRM_EXPORT_CONCRETE mmap_streambuf : public streambuf {
private:
    void   *m_addr  = nullptr;
    size_t  m_size  = 0UL;
public:
    bool is_open() const noexcept { return (!!m_addr); }

    mmap_streambuf(
        jw_size_t   size,
        int         prot,
        int         flags,
        int         fd
    ) noexcept;
    mmap_streambuf(const dyn_streambuf &) = delete;
    mmap_streambuf &operator=(const mmap_streambuf &) = delete;

    ~mmap_streambuf() noexcept override;
    bool wrbuf_trunc(jw_uoff_t length) noexcept override;
};



}
