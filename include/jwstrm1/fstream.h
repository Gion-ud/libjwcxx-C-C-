#pragma once
#include <jwstrm1/stream_iface.h>


#ifdef __cplusplus
extern "C" {
#endif

extern JWSTRM_EXPORT jw_text_istream_iface_t *jwstrm_g_stdin_ifstrm_p;
extern JWSTRM_EXPORT jw_text_ostream_iface_t *jwstrm_g_stdout_ofstrm_p;
extern JWSTRM_EXPORT jw_text_ostream_iface_t *jwstrm_g_stderr_ofstrm_p;

#define jwstrm_stdin  jwstrm_g_stdin_ifstrm_p
#define jwstrm_stdout jwstrm_g_stdout_ofstrm_p
#define jwstrm_stderr jwstrm_g_stderr_ofstrm_p

JWSTRM_EXPORT int jwstrm_open_ifstream(
    const char                 *filename,
    int                         oflag,
    jw_text_istream_iface_t   **out_strm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int jwstrm_open_ifstream_fd(
    int                         fd,
    jw_text_istream_iface_t   **out_strm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int jwstrm_open_ofstream(
    const char                 *filename,
    int                         oflag,
    jw_text_ostream_iface_t   **out_strm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int jwstrm_open_ofstream_fd(
    int                         fd,
    jw_text_ostream_iface_t   **out_strm_pp
) JWSTRM_NOEXCEPT;

#ifdef __cplusplus
}
#endif