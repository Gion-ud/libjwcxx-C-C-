#pragma once

#include <jwstrm1/txtstrm_iface.hxx>
#include <jwstrm1/streambuf.hxx>
#include <jwstrm1/handle.hxx>

namespace jwstrm {

using input_stream = text_istrm_iface;
using output_stream = text_ostrm_iface;
using stream = text_strm_iface;

JWSTRM_EXPORT int create_input_stream(
    streambuf      *sbuf_p,
    input_stream  **out_istrm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int create_output_stream(
    streambuf      *sbuf_p,
    output_stream **out_ostrm_pp
) JWSTRM_NOEXCEPT;

JWSTRM_EXPORT int create_stream(
    streambuf  *sbuf_p,
    stream    **out_strm_pp
) JWSTRM_NOEXCEPT;

using istrm_hndl    = _unique_strm_hndl<input_stream>;
using ostrm_hndl    = _unique_strm_hndl<output_stream>;
using strm_hndl     = _unique_strm_hndl<stream>;
using strmbuf_hndl  = _unique_hndl<streambuf, decltype(&destroy_streambuf)>;


}

