#pragma once

#include <jw/types.h>
typedef struct _jw_buf_stream_t {
    jw_byte    *s_base_p;
    jw_byte    *s_pos_p;
    jw_byte    *s_end_p;
} jw_buf_stream_t;


extern void
    jw_bufstrm_init(jw_buf_stream_t *strmp, jw_byte *basep, jw_byte *endp);

extern void jw_bufstrm_cleanup(jw_buf_stream_t *strmp);
extern jw_size_t jw_bufstrm_read(
    jw_buf_stream_t    *strmp,
    jw_byte            *destp,
    jw_size_t           cnt
);
inline jw_size_t jw_bufstrm_read_at(
    jw_buf_stream_t    *strmp,
    jw_uoff_t           off,
    jw_byte            *destp,
    jw_size_t           cnt
);
inline jw_size_t jw_bufstrm_write(
    jw_buf_stream_t    *strmp,
    const jw_byte      *srcp,
    jw_size_t           cnt
);
extern jw_size_t jw_bufstrm_write_at(
    jw_buf_stream_t    *strmp,
    jw_uoff_t           off,
    const jw_byte      *srcp,
    jw_size_t           cnt
);
extern jw_size_t jw_bufstrm_peek(
    jw_buf_stream_t    *strmp,
    jw_byte           **out_buf_pp
);
extern jw_uoff_t jw_bufstrm_seek(
    jw_buf_stream_t    *strmp,
    jw_uoff_t           off
);

inline void jw_bufstrm_init(jw_buf_stream_t *strmp, jw_byte *basep, jw_byte *endp) {
    if (!strmp || !basep || endp < basep) return;
    strmp->s_base_p = basep;
    strmp->s_pos_p  = basep;
    strmp->s_end_p  = endp;
}
inline void jw_bufstrm_cleanup(jw_buf_stream_t *strmp) {
    (void)strmp;
}


#include <string.h>
inline jw_size_t jw_bufstrm_read(
    jw_buf_stream_t    *strmp,
    jw_byte            *destp,
    jw_size_t           cnt
) {
    if (!strmp || !destp || !cnt) return 0UL;
    jw_off_t _navail = strmp->s_end_p - strmp->s_pos_p;
    if (_navail <= 0) return 0;
    jw_size_t _nread = (cnt > (jw_size_t)_navail) ? (jw_size_t)_navail : cnt;
    memcpy(destp, strmp->s_pos_p, _nread);
    strmp->s_pos_p += _nread;
    return _nread;
}

inline jw_size_t jw_bufstrm_read_at(
    jw_buf_stream_t    *strmp,
    jw_uoff_t           off,
    jw_byte            *destp,
    jw_size_t           cnt
) {
    if (!strmp || !destp || !cnt) return 0UL;
    jw_uoff_t slen = (jw_uoff_t)(strmp->s_end_p - strmp->s_base_p);
    if (off >= slen) return 0UL;
    jw_size_t _navail = slen - off;
    jw_size_t _nread = (cnt > _navail) ? _navail : cnt;

    memcpy(destp, strmp->s_base_p + off, _nread);
    return _nread;
}

inline jw_size_t jw_bufstrm_write(
    jw_buf_stream_t    *strmp,
    const jw_byte      *srcp,
    jw_size_t           cnt
) {
    if (!strmp || !srcp || !cnt) return 0UL;
    jw_off_t _navail = strmp->s_end_p - strmp->s_pos_p;
    if (_navail <= 0) return 0;
    jw_size_t _nwrite = (cnt > (jw_size_t)_navail) ? (jw_size_t)_navail : cnt;
    memcpy(strmp->s_pos_p, srcp, _nwrite);
    strmp->s_pos_p += _nwrite;
    return _nwrite;
}

inline jw_size_t jw_bufstrm_write_at(
    jw_buf_stream_t    *strmp,
    jw_uoff_t           off,
    const jw_byte      *srcp,
    jw_size_t           cnt
) {
    if (!strmp || !srcp || !cnt) return 0UL;
    jw_uoff_t slen = (jw_uoff_t)(strmp->s_end_p - strmp->s_base_p);
    if (off >= slen) return 0UL;
    jw_size_t _navail = slen - off;
    jw_size_t _nwrite = (cnt > _navail) ? _navail : cnt;

    memcpy(strmp->s_base_p + off, srcp, _nwrite);
    return _nwrite;
}

inline jw_size_t jw_bufstrm_peek(
    jw_buf_stream_t    *strmp,
    jw_byte           **out_buf_pp
) {
    if (!strmp || !out_buf_pp) return 0UL;
    *out_buf_pp = strmp->s_pos_p;
    return (jw_size_t)(strmp->s_end_p - strmp->s_pos_p);
}

inline jw_uoff_t jw_bufstrm_seek(
    jw_buf_stream_t    *strmp,
    jw_uoff_t           off
) {
    if (!strmp) return 0UL;
    jw_off_t slen = strmp->s_end_p - strmp->s_base_p;
    if (off > (jw_uoff_t)slen) off = slen;
    strmp->s_pos_p = strmp->s_base_p + off;
    return off;
}
