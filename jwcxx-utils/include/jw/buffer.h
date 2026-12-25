#pragma once

#ifdef _JWBUF_IMPL
#define _JW_FIXEDBUF_IMPL
#define _JW_DYNBUF_IMPL
#endif

#include <jw/fixedbuf.h>
#include <jw/dynbuf.h>
#include <stdarg.h>

typedef int (*jw_buf_trunc_fn)(jw_bufobj_t *, jw_size_t);

extern int _jw_buf_vprintf(
    jw_buffer_t            *bobj_p,
    const jw_buf_trunc_fn   buf_trunc,
    const char             *fmt,
    va_list                 args
);
extern int _jw_fixedbuf_vprintf(
    jw_fixedbuf_t  *dbuf_p,
    const char     *fmt,
    va_list         args
);
extern int _jw_dynbuf_vprintf(
    jw_dynbuf_t    *dbuf_p,
    const char     *fmt,
    va_list         args
);
extern int jw_fixedbuf_printf(
    jw_fixedbuf_t  *dbuf_p,
    const char     *fmt,
    ...
);
extern int jw_dynbuf_printf(
    jw_dynbuf_t    *dbuf_p,
    const char     *fmt,
    ...
);

#ifdef _JWBUF_IMPL
#include <stdio.h>
inline int _jw_buf_vprintf(
    jw_buffer_t            *bobj_p,
    const jw_buf_trunc_fn   buf_trunc,
    const char             *fmt,
    va_list                 args
) {
    va_list _args;
    va_copy(_args, args);
    int len = vsnprintf(NULL, 0UL, fmt, _args);
    va_end(_args);
    if (len < 0) return len;

    jw_uoff_t dest_off = bobj_p->b_length;
    jw_size_t new_bufsz = dest_off + len + 1;
    if (buf_trunc(bobj_p, new_bufsz) < 0) return -1;
    int ret = vsnprintf(
        (jw_char*)bobj_p->b_data + dest_off,
        len + 1,
        fmt,
        args
    );
    --bobj_p->b_length;
    return ret;
}

inline int _jw_dynbuf_vprintf(
    jw_dynbuf_t    *dbuf_p,
    const char     *fmt,
    va_list         args
) {
    return _jw_buf_vprintf(dbuf_p, &jw_dynbuf_truncate, fmt, args);
}

inline int _jw_fixedbuf_vprintf(
    jw_fixedbuf_t  *dbuf_p,
    const char     *fmt,
    va_list         args
) {
    return _jw_buf_vprintf(dbuf_p, &jw_fixedbuf_truncate, fmt, args);
}

inline int jw_dynbuf_printf(
    jw_dynbuf_t    *dbuf_p,
    const char     *fmt,
    ...
) {
    va_list args;
    va_start(args, fmt);
    int rc = _jw_dynbuf_vprintf(dbuf_p, fmt, args);
    va_end(args);
    return rc;
}

inline int jw_fixedbuf_printf(
    jw_fixedbuf_t  *dbuf_p,
    const char     *fmt,
    ...
) {
    va_list args;
    va_start(args, fmt);
    int rc = _jw_fixedbuf_vprintf(dbuf_p, fmt, args);
    va_end(args);
    return rc;
}
#endif

