#pragma once

#include <jwstrm1/txtstrm_iface.hxx>
#include <jwstrm1/handle.hxx>

namespace jwstrm {
using jw_file_desc_t = int;

JWSTRM_EXPORT int open_ifstream(
    const char         *filename,
    int                 oflag,
    text_istrm_iface  **out_strm_pp
) JWSTRM_NOEXCEPT;
JWSTRM_EXPORT int open_ifstream(
    jw_file_desc_t      fd,
    text_istrm_iface  **out_strm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int open_ofstream(
    const char         *filename,
    int                 oflag,
    text_ostrm_iface  **out_strm_pp
) JWSTRM_NOEXCEPT;
JWSTRM_EXPORT int open_ofstream(
    jw_file_desc_t      fd,
    text_ostrm_iface  **out_strm_pp
) JWSTRM_NOEXCEPT;

extern JWSTRM_EXPORT text_istrm_iface  *_g_stdin_ifstrm_p;
extern JWSTRM_EXPORT text_ostrm_iface  *_g_stdout_ofstrm_p;
extern JWSTRM_EXPORT text_ostrm_iface  *_g_stderr_ofstrm_p;

static auto *cin = _g_stdin_ifstrm_p;
static auto *cout = _g_stdout_ofstrm_p;
static auto *cerr = _g_stderr_ofstrm_p;

using ifstrm_hndl   = _unique_strm_hndl<text_istrm_iface>;
using ofstrm_hndl   = _unique_strm_hndl<text_ostrm_iface>;

}