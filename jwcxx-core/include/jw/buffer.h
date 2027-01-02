#pragma once

#include <jw/types.h>
#include <jw/compiler.h>
#include <stdarg.h>

typedef int (*jw_buf_trunc_fn)(jw_bufobj_t *, jw_size_t);

#pragma once

#ifdef __cplusplus
JW_EXTERN_C {
#endif

// jw_fixedbuf
JW_EXTERN int jw_fixedbuf_init(
    jw_fixedbuf_t  *bobj_p,
    void           *bufp,
    jw_size_t       bufsz
) JW_NOEXCEPT;

JW_EXTERN void jw_fixedbuf_cleanup(jw_fixedbuf_t *bobj_p) JW_NOEXCEPT;

JW_EXTERN int jw_fixedbuf_truncate(
    jw_fixedbuf_t  *bobj_p,
    jw_size_t       length
) JW_NOEXCEPT;

JW_EXTERN int jw_fixedbuf_append(
    jw_fixedbuf_t  *bobj_p,
    const void     *src_p,
    jw_size_t       src_len
) JW_NOEXCEPT;

// jw_dynbuf
JW_EXTERN int jw_dynbuf_init(jw_dynbuf_t *bobj_p) JW_NOEXCEPT;

JW_EXTERN void jw_dynbuf_cleanup(jw_dynbuf_t *bobj_p) JW_NOEXCEPT;

JW_EXTERN int jw_dynbuf_reserve(
    jw_dynbuf_t    *bobj_p,
    jw_size_t       new_bufsz
) JW_NOEXCEPT;

JW_EXTERN int jw_dynbuf_truncate(
    jw_dynbuf_t    *bobj_p,
    jw_size_t       length
) JW_NOEXCEPT;

JW_EXTERN int jw_dynbuf_append(
    jw_dynbuf_t    *bobj_p,
    const void     *src_p,
    jw_size_t       src_len
) JW_NOEXCEPT;

#define jw_fixedbuf_length(bobj_p) (bobj_p)->buf_length
#define jw_fixedbuf_capacity(bobj_p) (bobj_p)->buf_capacity
#define jw_fixedbuf_data(bobj_p) (bobj_p)->buf_data
#define jw_fixedbuf_reset(bobj_p) do { (bobj_p)->buf_length = 0UL; } while(0)

#define jw_dynbuf_length(bobj_p) (bobj_p)->buf_length
#define jw_dynbuf_capacity(bobj_p) (bobj_p)->buf_capacity
#define jw_dynbuf_data(bobj_p) (bobj_p)->buf_data
#define jw_dynbuf_reset(bobj_p) do { (bobj_p)->buf_length = 0UL; } while(0)


JW_EXTERN int _jw_buf_vprintf(
    jw_buffer_t            *bobj_p,
    const jw_buf_trunc_fn   buf_trunc,
    const char             *fmt,
    va_list                 args
) JW_NOEXCEPT;

JW_EXTERN int _jw_fixedbuf_vprintf(
    jw_fixedbuf_t  *dbuf_p,
    const char     *fmt,
    va_list         args
) JW_NOEXCEPT;

JW_EXTERN int _jw_dynbuf_vprintf(
    jw_dynbuf_t    *dbuf_p,
    const char     *fmt,
    va_list         args
) JW_NOEXCEPT;

JW_EXTERN int jw_fixedbuf_printf(
    jw_fixedbuf_t  *dbuf_p,
    const char     *fmt,
    ...
) JW_NOEXCEPT;

JW_EXTERN int jw_dynbuf_printf(
    jw_dynbuf_t    *dbuf_p,
    const char     *fmt,
    ...
) JW_NOEXCEPT;

#ifdef __cplusplus
}
#endif

//#define _JWBUF_INCLUDE_IMPL
#ifdef _JWBUF_INCLUDE_IMPL
#include "_buffer_impl.inl"
#endif // _JWBUF_INCLUDE_IMPL

