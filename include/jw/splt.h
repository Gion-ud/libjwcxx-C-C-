#pragma once
#include <jw/types.h>

typedef struct _jw_splitter_t {
    const char     *s_buf_cur;
    const char     *s_buf_end;
    unsigned char  *s_is_delim_ch_arr;
} jw_splitter_t;

extern int jw_splt_init(
    jw_splitter_t  *splt_p,
    const char     *strp,
    jw_size_t       len,
    const char     *delim_arr_cstr
);

extern const char *jw_splt_next_token(
    jw_splitter_t  *splt_p,
    const char    **out_tok_pp,
    jw_size_t      *out_toklen_p
);

extern int jw_count_str_delim(
    const char *strp,
    jw_size_t   len,
    int         delim_ch
);

//#define _JW_SPLT_IMPL

#ifdef _JW_SPLT_IMPL
#include <string.h>
#include <assert.h>

static unsigned char _jw_splt_is_delim_ch_arr[256];

inline int jw_splt_init(
    jw_splitter_t  *splt_p,
    const char     *strp,
    jw_size_t       len,
    const char     *delim_arr_cstr
) {
    if (!splt_p || !strp || !len || !delim_arr_cstr)
        return -1;

    splt_p->s_buf_cur           = strp;
    splt_p->s_buf_end           = strp + len;
    splt_p->s_is_delim_ch_arr   = _jw_splt_is_delim_ch_arr;

    size_t delim_cnt = strlen(delim_arr_cstr);
    memset(splt_p->s_is_delim_ch_arr, 0, 256);

    for (size_t i = 0ul; i < delim_cnt; ++i) {
        splt_p->s_is_delim_ch_arr[(int)delim_arr_cstr[i]] = 1; 
    }

    return 0;
}

inline int jw_count_str_delim(
    const char *strp,
    jw_size_t   len,
    int         delim_ch
) {
    if (!strp) return -1;

    const char *cur_p = strp;
    const char *end_p = cur_p + len;

    int delimc = 0;
    while (cur_p != end_p) {
        char *delim_pos_p = memchr(cur_p, delim_ch, end_p - cur_p);
        if (!delim_pos_p) break;
        cur_p = delim_pos_p + 1;
        ++delimc;
    }

    return delimc;
} 

inline const char *jw_splt_next_token(
    jw_splitter_t  *splt_p,
    const char    **out_tok_pp,
    jw_size_t      *out_toklen_p
) {
    if (
        !splt_p || !out_tok_pp || !out_toklen_p ||
        splt_p->s_buf_cur == splt_p->s_buf_end
    ) return NULL;

    assert(splt_p->s_buf_cur);
    assert(splt_p->s_buf_cur <= splt_p->s_buf_end);

    *out_tok_pp     = splt_p->s_buf_cur;
    *out_toklen_p   = 0UL;

    while (
        splt_p->s_buf_cur != splt_p->s_buf_end &&
        !splt_p->s_is_delim_ch_arr[(int)*splt_p->s_buf_cur]
    )
        ++splt_p->s_buf_cur;

    *out_toklen_p = splt_p->s_buf_cur - *out_tok_pp;

    if (splt_p->s_buf_cur != splt_p->s_buf_end) ++splt_p->s_buf_cur;

    return *out_tok_pp;
} 
#endif // _JW_SPLITTER_IMPL