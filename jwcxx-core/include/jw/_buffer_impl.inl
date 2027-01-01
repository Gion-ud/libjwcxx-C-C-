#pragma once

#include <jw/types.h>
#include <jw/compiler.h>
#include <stdarg.h>

#ifdef __cplusplus
JW_EXTERN_C {
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

JW_INLINE int jw_fixedbuf_init(
    jw_fixedbuf_t  *bobj_p,
    void           *bufp,
    jw_size_t       bufsz
) JW_NOEXCEPT {
    if (!bobj_p) return -1;

    bobj_p->buf_data        = (char*)bufp;
    bobj_p->buf_length      = 0UL;
    bobj_p->buf_capacity    = bufsz;

    return 0;
}

JW_INLINE void jw_fixedbuf_cleanup(jw_fixedbuf_t *bobj_p) JW_NOEXCEPT {
    if (!bobj_p) return;

    bobj_p->buf_data        = NULL;
    bobj_p->buf_length      = 0UL;
    bobj_p->buf_capacity    = 0UL;
}

JW_INLINE int jw_fixedbuf_append(
    jw_fixedbuf_t  *bobj_p,
    const void     *src_p,
    size_t          src_len
) JW_NOEXCEPT {
    if (!bobj_p || !src_p || !src_len) return -1;

    size_t new_len = bobj_p->buf_length + src_len;
    if (new_len > bobj_p->buf_capacity) return -1;

    memcpy(
        bobj_p->buf_data + bobj_p->buf_length,
        src_p,
        src_len
    );
    bobj_p->buf_length = new_len;

    return 0;
}

JW_INLINE int jw_fixedbuf_truncate(
    jw_fixedbuf_t  *bobj_p,
    jw_size_t       length
) JW_NOEXCEPT {
    if (!bobj_p) return -1;
    if (length > bobj_p->buf_capacity) return -1;
    bobj_p->buf_length = length;
    return 0;
}

JW_INLINE int jw_dynbuf_init(jw_dynbuf_t *bobj_p) JW_NOEXCEPT {
    if (!bobj_p) return -1;

    bobj_p->buf_data        = NULL;
    bobj_p->buf_length      = 0UL;
    bobj_p->buf_capacity    = 0UL;

    return 0;
}

JW_INLINE void jw_dynbuf_cleanup(jw_dynbuf_t *bobj_p) JW_NOEXCEPT {
    if (!bobj_p) return;

    free(bobj_p->buf_data);
    bobj_p->buf_data        = NULL;
    bobj_p->buf_length      = 0UL;
    bobj_p->buf_capacity    = 0UL;
}

JW_INLINE int jw_dynbuf_reserve(
    jw_dynbuf_t    *bobj_p,
    jw_size_t       new_bufsz
) JW_NOEXCEPT {
    if (!bobj_p) return -1;
    if (new_bufsz < bobj_p->buf_capacity) return 0;

    jw_char *new_buf = (jw_char*)realloc(bobj_p->buf_data, new_bufsz);
    if (!new_buf) return -1;
    bobj_p->buf_data        = new_buf;
    bobj_p->buf_capacity    = new_bufsz;

    return 0;
}

JW_INLINE int jw_dynbuf_append(
    jw_dynbuf_t    *bobj_p,
    const void     *src_p,
    size_t          src_len
) JW_NOEXCEPT {
    if (!bobj_p || !src_p || !src_len) return -1;

    size_t new_len = bobj_p->buf_length + src_len;
    if (new_len > bobj_p->buf_capacity) {
        size_t new_cap = (src_len > bobj_p->buf_capacity)
            ? new_len : bobj_p->buf_capacity * 2;

        if (jw_dynbuf_reserve(bobj_p, new_cap)) return -1;
    }

    memcpy(
        bobj_p->buf_data + bobj_p->buf_length,
        src_p,
        src_len
    );
    bobj_p->buf_length = new_len;

    return 0;
}

JW_INLINE int jw_dynbuf_truncate(
    jw_dynbuf_t    *bobj_p,
    jw_size_t       length
) JW_NOEXCEPT {
    if (!bobj_p) return -1;
    if (length > bobj_p->buf_capacity) {
        if (jw_dynbuf_reserve(bobj_p, length)) return -1;
    }
    bobj_p->buf_length = length;
    return 0;
}

JW_INLINE int _jw_buf_vprintf(
    jw_buffer_t            *bobj_p,
    const jw_buf_trunc_fn   buf_trunc,
    const char             *fmt,
    va_list                 args
) JW_NOEXCEPT {
    va_list _args;
    va_copy(_args, args);
    int len = vsnprintf(NULL, 0UL, fmt, _args);
    va_end(_args);
    if (len < 0) return len;

    jw_uoff_t dest_off = bobj_p->buf_length;
    jw_size_t new_bufsz = dest_off + len + 1;
    if (buf_trunc(bobj_p, new_bufsz) < 0) return -1;
    int ret = vsnprintf(
        bobj_p->buf_data + dest_off,
        len + 1,
        fmt,
        args
    );
    --bobj_p->buf_length;
    return ret;
}

JW_INLINE int _jw_dynbuf_vprintf(
    jw_dynbuf_t    *dbuf_p,
    const char     *fmt,
    va_list         args
) JW_NOEXCEPT {
    return _jw_buf_vprintf(dbuf_p, &jw_dynbuf_truncate, fmt, args);
}

JW_INLINE int _jw_fixedbuf_vprintf(
    jw_fixedbuf_t  *dbuf_p,
    const char     *fmt,
    va_list         args
) JW_NOEXCEPT {
    return _jw_buf_vprintf(dbuf_p, &jw_fixedbuf_truncate, fmt, args);
}

JW_INLINE int jw_dynbuf_printf(
    jw_dynbuf_t    *dbuf_p,
    const char     *fmt,
    ...
) JW_NOEXCEPT {
    va_list args;
    va_start(args, fmt);
    int rc = _jw_dynbuf_vprintf(dbuf_p, fmt, args);
    va_end(args);
    return rc;
}

JW_INLINE int jw_fixedbuf_printf(
    jw_fixedbuf_t  *dbuf_p,
    const char     *fmt,
    ...
) JW_NOEXCEPT {
    va_list args;
    va_start(args, fmt);
    int rc = _jw_fixedbuf_vprintf(dbuf_p, fmt, args);
    va_end(args);
    return rc;
}

#ifdef __cplusplus
}
#endif


