#pragma once

#include <jwstrm1/stream_iface.hxx>
#include <jwstrm1/txtstrm_iface.hxx>

//#define JWSTRM_PURE_INTERFACE

namespace jwstrm {
using fdstream = stream_iface;

JWSTRM_EXPORT extern fdstream *_g_stdin_fdstrm_p;
JWSTRM_EXPORT extern fdstream *_g_stdout_fdstrm_p;
JWSTRM_EXPORT extern fdstream *_g_stderr_fdstrm_p;

static auto stdin_fdstrm    = _g_stdin_fdstrm_p;
static auto stdout_fdstrm   = _g_stdout_fdstrm_p;
static auto stderr_fdstrm   = _g_stderr_fdstrm_p;

JWSTRM_EXPORT int open_fdstream(
    const char     *filename,
    int             oflag,
    stream_iface  **out_strm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int open_fdstream(
    int             fd,
    stream_iface  **out_strm_pp
) JWSTRM_NOEXCEPT;


}

