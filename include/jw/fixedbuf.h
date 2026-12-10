#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <jw/types.h>

extern int jw_fixedbuf_init(
    jw_fixedbuf_t  *bobj_p,
    void           *bufp,
    jw_size_t       bufsz
);
extern void jw_fixedbuf_cleanup(jw_fixedbuf_t *bobj_p);
extern int jw_fixedbuf_truncate(
    jw_fixedbuf_t  *bobj_p,
    jw_size_t       length
);
extern int jw_fixedbuf_append(
    jw_fixedbuf_t  *bobj_p,
    const void     *src_p,
    jw_size_t       src_len
);

#define jw_fixedbuf_length(bobj_p) (bobj_p)->b_length
#define jw_fixedbuf_capacity(bobj_p) (bobj_p)->b_capacity
#define jw_fixedbuf_data(bobj_p) (bobj_p)->b_data
#define jw_fixedbuf_reset(bobj_p) do { bobj_p->b_length = 0UL; } while(0)

//#define _JW_FIXEDBUF_IMPL
#ifdef _JW_FIXEDBUF_IMPL

#include <stdlib.h>
#include <string.h>

inline int jw_fixedbuf_init(
    jw_fixedbuf_t  *bobj_p,
    void           *bufp,
    jw_size_t       bufsz
) {
    if (!bobj_p) return -1;

    bobj_p->b_data      = (jw_byte*)bufp;
    bobj_p->b_length    = 0UL;
    bobj_p->b_capacity  = bufsz;

    return 0;
}

inline void jw_fixedbuf_cleanup(jw_fixedbuf_t *bobj_p) {
    if (!bobj_p) return;

    bobj_p->b_data      = NULL;
    bobj_p->b_length    = 0UL;
    bobj_p->b_capacity  = 0UL;
}

inline int jw_fixedbuf_append(
    jw_fixedbuf_t  *bobj_p,
    const void     *src_p,
    size_t          src_len
) {
    if (!bobj_p || !src_p || !src_len) return -1;

    size_t new_len = bobj_p->b_length + src_len;
    if (new_len > bobj_p->b_capacity) return -1;

    memcpy(
        (jw_byte*)bobj_p->b_data + bobj_p->b_length,
        src_p,
        src_len
    );
    bobj_p->b_length = new_len;

    return 0;
}

inline int jw_fixedbuf_truncate(
    jw_fixedbuf_t  *bobj_p,
    jw_size_t       length
) {
    if (!bobj_p) return -1;
    if (length > bobj_p->b_capacity) return -1;
    bobj_p->b_length = length;
    return 0;
}


#endif /*_JW_DYNBUF_IMPL*/

#ifdef __cplusplus
}
#endif

