#pragma once
#include <jwstrm1/stream_iface.h>


#ifdef __cplusplus
extern "C" {
#endif

typedef jw_text_istream_iface_t   jwstrm_input_stream_t;
typedef jw_text_ostream_iface_t   jwstrm_output_stream_t;
typedef jw_text_stream_iface_t    jwstrm_stream_t;

JWSTRM_EXPORT int jwstrm_create_input_stream(
    jwstrm_streambuf_t         *sbufp,
    jwstrm_input_stream_t     **out_istm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int jwstrm_create_output_stream(
    jwstrm_streambuf_t         *sbuf_p,
    jwstrm_output_stream_t    **out_ostm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int jwstrm_create_stream(
    jwstrm_streambuf_t     *sbuf_p,
    jwstrm_stream_t       **out_strm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT jwstrm_streambuf_t *
    jwstrm_create_strmbuf(
        const jw_char  *rbase_p,
        const jw_char  *rend_p,
        jw_char        *wbase_p,
        jw_char        *wend_p
    ) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT jwstrm_streambuf_t *
    jwstrm_create_dynstrmbuf() JWSTRM_NOEXCEPT;

JWSTRM_EXPORT jwstrm_streambuf_t *
    jwstrm_create_mmap_strmbuf(
        jw_size_t   size,
        int         prot,
        int         flags,
        int         fd
    ) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT void  
    jwstrm_destroy_strmbuf(jwstrm_streambuf_t *sbufp) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int jwstrm_get_strmbuf_view(
    const jwstrm_streambuf_t   *sbufp,
    jw_strmbuf_view_t          *out_sbv_p
) JWSTRM_NOEXCEPT;


#ifdef __cplusplus
}
#endif