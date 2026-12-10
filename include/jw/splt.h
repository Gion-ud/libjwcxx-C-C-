#pragma once
#include <jw/types.h>

typedef struct jw_splt_t {
    const char     *s_buf_cur;
    const char     *s_buf_end;
    unsigned char  *s_is_delim_ch_arr;
} jw_splt_t;

typedef jw_strview_t jw_splt_token_t;

extern int jw_splt_init(
    jw_splt_t      *splt_p,
    jw_strview_t   *strview_p,
    const char     *delim_arr_cstr
);

extern jw_splt_token_t *jw_splt_next_token(
    jw_splt_t          *splt_p,
    jw_splt_token_t    *out_tok_p
);

extern int jw_count_str_delim(
    const jw_strview_t *strview_p,
    int                 delim_ch
);

//#define _JW_SPLT_IMPL

#ifdef _JW_SPLT_IMPL
#include <string.h>
#include <assert.h>

static unsigned char _jw_splt_is_delim_ch_arr[256];

inline int jw_splt_init(
    jw_splt_t      *splt_p,
    jw_strview_t   *strview_p,
    const char     *delim_arr_cstr
) {
    if (!splt_p || !strview_p || !delim_arr_cstr)
        return -1;

    splt_p->s_buf_cur           = strview_p->sv_data;
    splt_p->s_buf_end           = strview_p->sv_data + strview_p->sv_length;
    splt_p->s_is_delim_ch_arr   = _jw_splt_is_delim_ch_arr;

    size_t delim_cnt = strlen(delim_arr_cstr);
    memset(splt_p->s_is_delim_ch_arr, 0, 256);

    for (size_t i = 0ul; i < delim_cnt; ++i) {
        splt_p->s_is_delim_ch_arr[(int)delim_arr_cstr[i]] = 1; 
    }

    return 0;
}

inline int jw_count_str_delim(
    const jw_strview_t *strview_p,
    int                 delim_ch
) {
    if (!strview_p) return -1;

    const char *cur_p = strview_p->sv_data;
    const char *end_p = cur_p + strview_p->sv_length;

    int delimc = 0;
    while (cur_p != end_p) {
        char *delim_pos_p = memchr(cur_p, delim_ch, end_p - cur_p);
        if (!delim_pos_p) break;
        cur_p = delim_pos_p + 1;
        ++delimc;
    }

    return delimc;
} 

inline jw_splt_token_t *jw_splt_next_token(
    jw_splt_t          *splt_p,
    jw_splt_token_t    *out_tok_p
) {
    if (
        !splt_p || !out_tok_p ||
        splt_p->s_buf_cur == splt_p->s_buf_end
    ) return NULL;

    assert(splt_p->s_buf_cur);
    assert(splt_p->s_buf_cur <= splt_p->s_buf_end);

    out_tok_p->sv_data      = splt_p->s_buf_cur;
    out_tok_p->sv_length    = 0UL;

    while (
        splt_p->s_buf_cur != splt_p->s_buf_end &&
        !splt_p->s_is_delim_ch_arr[(int)*splt_p->s_buf_cur]
    )
        ++splt_p->s_buf_cur;

    out_tok_p->sv_length = splt_p->s_buf_cur - out_tok_p->sv_data;

    if (splt_p->s_buf_cur != splt_p->s_buf_end) ++splt_p->s_buf_cur;

    return out_tok_p;
} 
#endif // _JW_SPLITTER_IMPL