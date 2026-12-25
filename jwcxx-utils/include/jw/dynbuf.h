#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <jw/types.h>

extern int jw_dynbuf_init(jw_dynbuf_t *bobj_p);
extern void jw_dynbuf_cleanup(jw_dynbuf_t *bobj_p);
extern int jw_dynbuf_reserve(
    jw_dynbuf_t    *bobj_p,
    jw_size_t       new_bufsz
);
extern int jw_dynbuf_truncate(
    jw_dynbuf_t    *bobj_p,
    jw_size_t       length
);
extern int jw_dynbuf_append(
    jw_dynbuf_t    *bobj_p,
    const void     *src_p,
    jw_size_t       src_len
);

#define jw_dynbuf_length(bobj_p) (bobj_p)->b_length
#define jw_dynbuf_capacity(bobj_p) (bobj_p)->b_capacity
#define jw_dynbuf_data(bobj_p) (bobj_p)->b_data
#define jw_dynbuf_reset(bobj_p) do { bobj_p->b_length = 0UL; } while(0)

#define _JW_DYNBUF_IMPL

#ifdef _JW_DYNBUF_IMPL
//#define JW_DYNBUF_INIT_CAP 32u

#include <stdlib.h>
#include <string.h>

inline int jw_dynbuf_init(jw_dynbuf_t *bobj_p) {
    if (!bobj_p) return -1;

    bobj_p->b_data      = NULL;
    bobj_p->b_length    = 0UL;
    bobj_p->b_capacity  = 0UL;

    return 0;
}

inline void jw_dynbuf_cleanup(jw_dynbuf_t *bobj_p) {
    if (!bobj_p) return;

    free(bobj_p->b_data);
    bobj_p->b_data      = NULL;
    bobj_p->b_length    = 0UL;
    bobj_p->b_capacity  = 0UL;
}

inline int jw_dynbuf_reserve(
    jw_dynbuf_t    *bobj_p,
    jw_size_t       new_bufsz
) {
    if (!bobj_p) return -1;
    if (new_bufsz < bobj_p->b_capacity) return 0;

    jw_byte *new_buf = (jw_byte*)realloc(bobj_p->b_data, new_bufsz);
    if (!new_buf) return -1;
    bobj_p->b_data        = new_buf;
    bobj_p->b_capacity    = new_bufsz;

    return 0;
}

inline int jw_dynbuf_append(
    jw_dynbuf_t    *bobj_p,
    const void     *src_p,
    size_t          src_len
) {
    if (!bobj_p || !src_p || !src_len) return -1;

    size_t new_len = bobj_p->b_length + src_len;
    if (new_len > bobj_p->b_capacity) {
        size_t new_cap = (src_len > bobj_p->b_capacity)
            ? new_len : bobj_p->b_capacity * 2;

        if (jw_dynbuf_reserve(bobj_p, new_cap)) return -1;
    }

    memcpy(
        (jw_byte*)bobj_p->b_data + bobj_p->b_length,
        src_p,
        src_len
    );
    bobj_p->b_length = new_len;

    return 0;
}

inline int jw_dynbuf_truncate(
    jw_dynbuf_t    *bobj_p,
    jw_size_t       length
) {
    if (!bobj_p) return -1;
    if (length > bobj_p->b_capacity) {
        if (jw_dynbuf_reserve(bobj_p, length)) return -1;
    }
    bobj_p->b_length = length;
    return 0;
}


#endif /*_JW_DYNBUF_IMPL*/

#ifdef __cplusplus
}
#endif

