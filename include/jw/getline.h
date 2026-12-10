#pragma once

#ifdef _JW_GETLINE_IMPL
#define _JWBUF_IMPL
#endif

#include <jw/buffer.h>
#include <stdio.h>

#define _JW_GETLINE_CHUNK_SIZE 32UL

#ifdef __cplusplus
extern "C" {
#endif

extern int _jw_buf_getline_impl(
    jw_buffer_t            *bufp,
    FILE                   *strmp,
    const jw_buf_trunc_fn   buf_trunc
);
extern int jw_dynbuf_getline(
    jw_dynbuf_t    *bufp,
    FILE           *strmp
);
#define jw_getline(bufp, strmp) jw_dynbuf_getline(bufp, strmp)


//#define _JW_GETLINE_IMPL

#ifdef _JW_GETLINE_IMPL
inline int _jw_buf_getline_impl(
    jw_buffer_t            *bufp,
    FILE                   *strmp,
    const jw_buf_trunc_fn   buf_trunc
) {
    if (!bufp || !strmp) return -1;
    const size_t chunksz = _JW_GETLINE_CHUNK_SIZE;
    if (buf_trunc(bufp, chunksz) < 0) return -1;
    bufp->b_length = 0UL;

    size_t line_len = 0UL;
    int idx = 1;
    while (fgets((jw_char*)bufp->b_data + line_len, chunksz, strmp) != NULL) {
        size_t nread = strlen((jw_char*)bufp->b_data + line_len);
        line_len += nread;
        if (line_len && *(bufp->b_data + line_len - 1) == '\n') break;
        if (buf_trunc(bufp, (++idx) * chunksz) < 0) return -1;
    }
    bufp->b_length = line_len;
    return 0;
}

inline int jw_dynbuf_getline(
    jw_dynbuf_t    *bufp,
    FILE           *strmp
) {
    return _jw_buf_getline_impl(bufp, strmp, &jw_dynbuf_truncate);
}

#endif // _JW_GETLINE_IMPL

#ifdef __cplusplus
}
#endif