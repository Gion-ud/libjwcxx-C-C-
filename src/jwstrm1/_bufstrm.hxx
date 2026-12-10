#pragma once

#include <jwstrm1/stream.hxx>

namespace jwstrm {

namespace _sbuf_rd {
int read(
    streambuf  *sbufp,
    void       *dest_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
) noexcept;

int read_at(
    streambuf  *sbufp,
    jw_uoff_t   uoffset,
    void       *dest_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
) noexcept;

int seek_rpos(
    streambuf  *sbufp,
    jw_off_t    offset,
    int         origin,
    jw_uoff_t  *out_uoffset_p
) noexcept;
}

namespace _sbuf_wr {
int write(
    streambuf  *sbufp,
    const void *src_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
) noexcept;

int write_at(
    streambuf  *sbufp,
    jw_uoff_t   uoffset,
    const void *src_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
) noexcept;

int seek_wpos(
    streambuf  *sbufp,
    jw_off_t    offset,
    int         origin,
    jw_uoff_t  *out_uoffset_p
) noexcept;

int truncate(
    streambuf  *sbufp,
    jw_size_t   length,
    jw_size_t  *out_length_p
) noexcept;

int flush(streambuf *sbufp) noexcept;

int sync(streambuf *sbufp) noexcept;
}

namespace _sbuf_rdtxt {
int getc(streambuf *sbufp) noexcept;

int peek(
    streambuf      *sbufp,
    const char    **out_rembuf_pp,
    jw_size_t      *out_remlen_p
) noexcept;

int readln(
    streambuf  *sbufp,
    char       *dest_p,
    jw_size_t   dest_len,
    int         delim_ch,
    jw_size_t  *out_count_p
) noexcept;

int getline(
    streambuf      *sbufp,
    jwcxx::buffer  *dest_bufp,
    int             delim_ch
) noexcept;

int _jw_c_dynbuf_getline(
    streambuf      *sbufp,
    jw_dynbuf_t    *dest_bufp,
    int             delim_ch
) noexcept;
}

namespace _sbuf_wrtxt {
int putc(streambuf *sbufp, int ch) noexcept;

int _vprintf(
    streambuf  *sbufp,
    const char *fmt,
    va_list     args
) noexcept;
}

}