#pragma once
#include <jwstrm1/types.h>
#include <jw/interface.h>


// unsupported interface: return JWSTRM_ENOTSUP
namespace jwstrm {

struct streambuf;

interface _stream_common_iface {
    virtual ~_stream_common_iface() noexcept = default;
    virtual int close() noexcept = 0;
    virtual int get_storage(
        streambuf **out_storage_pp
    ) const noexcept = 0;
};

interface _input_stream_only_iface {
    virtual ~_input_stream_only_iface() noexcept = default;

    virtual int read(
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept = 0;
    virtual int read_at(
        jw_uoff_t   uoffset,
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept = 0;
    virtual int seek_rpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept = 0; 
};

interface _output_stream_only_iface {
    virtual ~_output_stream_only_iface() noexcept = default;

    virtual int write(
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept = 0;
    virtual int write_at(
        jw_uoff_t   uoffset,
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept = 0;
    virtual int seek_wpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept = 0; 
    virtual int truncate(
        jw_size_t   length,
        jw_size_t  *out_length_p
    ) noexcept = 0;
    virtual int flush() noexcept = 0;
    virtual int sync() noexcept = 0;
};

interface input_stream_iface :
    public _stream_common_iface,
    public _input_stream_only_iface
{
    virtual ~input_stream_iface() noexcept = default;
};


using stream_common_iface = _stream_common_iface;
using input_stream_only_iface = _input_stream_only_iface;
using output_stream_only_iface = _output_stream_only_iface;


interface output_stream_iface :
    public _stream_common_iface,
    public _output_stream_only_iface
{
    virtual ~output_stream_iface() noexcept = default;
};

interface stream_iface :
    public _stream_common_iface,
    public _input_stream_only_iface,
    public _output_stream_only_iface
{
    virtual ~stream_iface() noexcept = default;
};


}
