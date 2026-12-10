#pragma once
#include <jwstrm1/stream_iface.h>


#ifdef __cplusplus
extern "C" {
#endif

typedef jw_stream_iface_t   jwstrm_fdstrm_t;

extern JWSTRM_EXPORT jwstrm_fdstrm_t *jwstrm_g_stdin_fdstrm_p;
extern JWSTRM_EXPORT jwstrm_fdstrm_t *jwstrm_g_stdout_fdstrm_p;
extern JWSTRM_EXPORT jwstrm_fdstrm_t *jwstrm_g_stderr_fdstrm_p;

#define jwfdstrm_stdin  jwstrm_g_stdin_fdstrm_p
#define jwfdstrm_stdout jwstrm_g_stdout_fdstrm_p
#define jwfdstrm_stderr jwstrm_g_stderr_fdstrm_p

JWSTRM_EXPORT int jwstrm_open_fdstrm(
    const char         *filename,
    int                 oflag,
    jwstrm_fdstrm_t   **out_strm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int jwstrm_open_fdstrm_onfd(
    int                 fd,
    jwstrm_fdstrm_t   **out_strm_pp
) JWSTRM_NOEXCEPT;

#ifdef __cplusplus
}
#endif