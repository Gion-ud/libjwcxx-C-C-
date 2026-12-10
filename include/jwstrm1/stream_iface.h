#pragma once
#include <jwstrm1/types.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

//typedef struct _jwstrm_streambuf_t jwstrm_streambuf_t;

#ifdef __cplusplus
extern "C++" {
#include <jwstrm1/_priv/streambuf.hxx>
#include <jwcxx/buffer.hxx>
typedef jwstrm::streambuf jwstrm_streambuf_t;
typedef jwcxx::buffer jwstrm_cxx_buffer_t;
}
#else
typedef void jwstrm_streambuf_t;
#endif

// _jwstrm_stream_common_base_iface
typedef int (*jwstrm_close_func)(void *_this);
typedef int (*jwstrm_get_storage_func)(
    void   *_this,
    void  **out_storage_pp
);
typedef int (*jwstrm_swap_strmbuf_func)(
    void                   *_this,
    jwstrm_streambuf_t    **strmbuf_pp
);

// _jwstrm_input_stream_only_iface
typedef int (*jwstrm_read_func)(
    void       *_this,
    void       *dest_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
);
typedef int (*jwstrm_read_at_func)(
    void       *_this,
    jw_uoff_t   uoffset,
    void       *dest_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
);
typedef int (*jwstrm_seek_rpos_func)(
    void       *_this,
    jw_off_t    offset,
    int         origin,
    jw_uoff_t  *out_uoffset_p
);

// _jwstrm_output_stream_only_iface
typedef int (*jwstrm_write_func)(
    void       *_this,
    const void *src_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
);
typedef int (*jwstrm_write_at_func)(
    void       *_this,
    jw_uoff_t   uoffset,
    const void *src_p,
    jw_size_t   count,
    jw_size_t  *out_count_p
);
typedef int (*jwstrm_seek_wpos_func)(
    void       *_this,
    jw_off_t    offset,
    int         origin,
    jw_uoff_t  *out_uoffset_p
);
typedef int (*jwstrm_truncate_func)(
    void       *_this,
    jw_size_t   length,
    jw_size_t  *out_length_p
);
typedef int (*jwstrm_flush_func)(void *_this);
typedef int (*jwstrm_sync_func)(void *_this);

// _jwstrm_text_istrm_only_iface
typedef int (*jwstrm_peek_func)(
    void           *_this,
    const char    **out_rembuf_pp,
    jw_size_t      *out_remlen_p
);
typedef int (*jwstrm_readln_func)(
    void       *_this,
    char       *dest_p,
    jw_size_t   dest_len,
    int         delim_ch,
    jw_size_t  *out_count_p
);
typedef int (*jwstrm_getline_func)(
    void           *_this,
    jw_dynbuf_t    *dest_bufp,
    int             delim_ch
);

// _jwstrm_text_ostrm_only_iface
typedef int (*jwstrm_printf_func)(
    void       *_this,
    const char *fmt,
    ... 
);
typedef int (*_jwstrm_vprintf_func)(
    void       *_this,
    const char *fmt,
    va_list     args
);


#define _JWSTRM_INVOKE(strm_p, method, ...) (strm_p)->vtbl_p->method(strm_p,## __VA_ARGS__)

#define jwstrm_close(strm_p, ...) _JWSTRM_INVOKE(strm_p, close,## __VA_ARGS__)
#define jwstrm_get_storage(strm_p, ...) _JWSTRM_INVOKE(strm_p, get_storage,## __VA_ARGS__)
#define jwstrm_read(strm_p, ...) _JWSTRM_INVOKE(strm_p, read,## __VA_ARGS__)
#define jwstrm_read_at(strm_p, ...) _JWSTRM_INVOKE(strm_p, read_at,## __VA_ARGS__)
#define jwstrm_seek_rpos(strm_p, ...) _JWSTRM_INVOKE(strm_p, seek_rpos,## __VA_ARGS__)
#define jwstrm_write(strm_p, ...) _JWSTRM_INVOKE(strm_p, write,## __VA_ARGS__)
#define jwstrm_write_at(strm_p, ...) _JWSTRM_INVOKE(strm_p, write_at,## __VA_ARGS__)
#define jwstrm_seek_wpos(strm_p, ...) _JWSTRM_INVOKE(strm_p, seek_wpos,## __VA_ARGS__)
#define jwstrm_truncate(strm_p, ...) _JWSTRM_INVOKE(strm_p, truncate,## __VA_ARGS__)
#define jwstrm_flush(strm_p, ...) _JWSTRM_INVOKE(strm_p, flush,## __VA_ARGS__)
#define jwstrm_sync(strm_p, ...) _JWSTRM_INVOKE(strm_p, sync,## __VA_ARGS__)
#define jwstrm_peek(strm_p, ...) _JWSTRM_INVOKE(strm_p, peek,## __VA_ARGS__)
#define jwstrm_readln(strm_p, ...) _JWSTRM_INVOKE(strm_p, readln,## __VA_ARGS__)
#define jwstrm_getline(strm_p, ...) _JWSTRM_INVOKE(strm_p, getline,## __VA_ARGS__)
#define jwstrm_printf(strm_p, ...) _JWSTRM_INVOKE(strm_p, printf,## __VA_ARGS__)
#define jwstrm_vprintf(strm_p, ...) _JWSTRM_INVOKE(strm_p, _vprintf,## __VA_ARGS__)


#define JWSTRM_DECL_STRM_COMMON_METHODS \
    jwstrm_close_func           close;          \
    jwstrm_get_storage_func     get_storage;    \
//  jwstrm_swap_strmbuf_func    swap_strmbuf;


#define JWSTRM_DECL_ISTRM_ONLY_METHODS \
    jwstrm_read_func        read;       \
    jwstrm_read_at_func     read_at;    \
    jwstrm_seek_rpos_func   seek_rpos;  \

#define JWSTRM_DECL_OSTRM_ONLY_METHODS \
    jwstrm_write_func       write;      \
    jwstrm_write_at_func    write_at;   \
    jwstrm_seek_wpos_func   seek_wpos;  \
    jwstrm_truncate_func    truncate;   \
    jwstrm_flush_func       flush;      \
    jwstrm_sync_func        sync;


#define JWSTRM_DECL_TEXT_ISTRM_ONLY_METHODS \
    jwstrm_peek_func    peek;   \
    jwstrm_readln_func  readln; \
    jwstrm_getline_func getline;


#define JWSTRM_DECL_TEXT_OSTRM_ONLY_METHODS \
    jwstrm_printf_func      printf;     \
    _jwstrm_vprintf_func    _vprintf;   \

typedef struct _jw_input_stream_iface_t jw_input_stream_iface_t;
typedef struct _jw_output_stream_iface_t jw_output_stream_iface_t;
typedef struct _jw_stream_iface_t jw_stream_iface_t;
typedef struct _jw_text_istream_iface_t jw_text_istream_iface_t;
typedef struct _jw_text_ostream_iface_t jw_text_ostream_iface_t;
typedef struct _jw_text_stream_iface_t jw_text_stream_iface_t;

typedef struct _jw_input_stream_vtbl_t {
    JWSTRM_DECL_STRM_COMMON_METHODS
    JWSTRM_DECL_ISTRM_ONLY_METHODS
} jw_input_stream_vtbl_t;

typedef struct _jw_output_stream_vtbl_t {
    JWSTRM_DECL_STRM_COMMON_METHODS
    JWSTRM_DECL_OSTRM_ONLY_METHODS
} jw_output_stream_vtbl_t;

typedef struct _jw_stream_vtbl_t {
    JWSTRM_DECL_STRM_COMMON_METHODS
    JWSTRM_DECL_ISTRM_ONLY_METHODS
    JWSTRM_DECL_OSTRM_ONLY_METHODS
} jw_stream_vtbl_t;


typedef struct _jw_text_istream_vtbl_t {
    JWSTRM_DECL_STRM_COMMON_METHODS
    JWSTRM_DECL_ISTRM_ONLY_METHODS
    JWSTRM_DECL_TEXT_ISTRM_ONLY_METHODS
} jw_text_istream_vtbl_t;

typedef struct _jw_text_ostream_vtbl_t {
    JWSTRM_DECL_STRM_COMMON_METHODS
    JWSTRM_DECL_OSTRM_ONLY_METHODS
    JWSTRM_DECL_TEXT_OSTRM_ONLY_METHODS
} jw_text_ostream_vtbl_t;

typedef struct _jw_text_stream_vtbl_t {
    JWSTRM_DECL_STRM_COMMON_METHODS
    JWSTRM_DECL_ISTRM_ONLY_METHODS
    JWSTRM_DECL_OSTRM_ONLY_METHODS
    JWSTRM_DECL_TEXT_ISTRM_ONLY_METHODS
    JWSTRM_DECL_TEXT_OSTRM_ONLY_METHODS
} jw_text_stream_vtbl_t;


struct _jw_input_stream_iface_t {
    const jw_input_stream_vtbl_t   *vtbl_p;
};
struct _jw_output_stream_iface_t {
    const jw_output_stream_vtbl_t  *vtbl_p;
};
struct _jw_stream_iface_t {
    const jw_stream_vtbl_t *vtbl_p;
};
struct _jw_text_istream_iface_t {
    const jw_text_istream_vtbl_t *vtbl_p;
};
struct _jw_text_ostream_iface_t {
    const jw_text_ostream_vtbl_t *vtbl_p;
};
struct _jw_text_stream_iface_t {
    const jw_text_stream_vtbl_t  *vtbl_p;
};


#ifdef __cplusplus
}
#endif

