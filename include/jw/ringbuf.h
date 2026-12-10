#pragma once
#include <jw/types.h>

typedef struct _jw_ringbuf_t {
    jw_byte    *rb_bufp;
    jw_size_t   rb_bufsz;
    jw_uoff_t   rb_rpos;
    jw_uoff_t   rb_wpos;
} jw_ringbuf_t;

// count = (capacity + wpos - rpos) % capacity
// wpos = (rpos + count) % capacity

#define jw_ringbuf_length(rbp) \
    (((rbp)->rb_bufsz + (rbp)->rb_wpos - (rbp)->rb_rpos) % (rbp)->rb_bufsz)

#define jw_ringbuf_data(rbp) ((rbp)->rb_bufp)
#define jw_ringbuf_capacity(rbp) ((rbp)->rb_bufsz)
#define jw_ringbuf_get_rpos(rbp) ((rbp)->rb_rpos)
#define jw_ringbuf_get_wpos(rbp) ((rbp)->rb_wpos)


extern void jw_ringbuf_init(
    jw_ringbuf_t   *rbp,
    void           *bufp,
    jw_size_t       bufsz
);
extern void jw_ringbuf_reset(jw_ringbuf_t *rbp);
extern void jw_ringbuf_cleanup(jw_ringbuf_t *rbp);
extern jw_ssize_t jw_ringbuf_read(
    jw_ringbuf_t   *rbp,
    void           *dest_p,
    jw_size_t       count
);
extern jw_ssize_t jw_ringbuf_write(
    jw_ringbuf_t   *rbp,
    const void     *src_p,
    jw_size_t       count
);

inline void jw_ringbuf_init(
    jw_ringbuf_t   *rbp,
    void           *bufp,
    jw_size_t       bufsz
) {
    if (!rbp || !bufp || bufsz < 2UL) return;
    rbp->rb_bufp    = (jw_byte*)bufp;
    rbp->rb_bufsz   = bufsz;
    rbp->rb_rpos    = 0L;
    rbp->rb_wpos    = 0L;
}

inline void jw_ringbuf_reset(jw_ringbuf_t *rbp) {
    if (!rbp) return;
    rbp->rb_rpos    = 0L;
    rbp->rb_wpos    = 0L;
}

inline void jw_ringbuf_cleanup(jw_ringbuf_t *rbp) {
    (void)rbp;
}

#include <string.h>
inline jw_ssize_t jw_ringbuf_read(
    jw_ringbuf_t   *rbp,
    void           *dest_p,
    jw_size_t       count
) {
    if (!rbp || !dest_p) return -1L;

    jw_size_t len = jw_ringbuf_length(rbp); // avaliable bytes
    jw_size_t _nread = (count <= len) ? count : len;
    if (!_nread) return 0L;

    jw_size_t _rem = rbp->rb_bufsz - rbp->rb_rpos;
    jw_size_t _nread1 = (_nread <= _rem) ? _nread : _rem;
    memcpy(dest_p, rbp->rb_bufp + rbp->rb_rpos, _nread1);

    jw_size_t _nread2 = _nread - _nread1;
    if (_nread2) {
        memcpy(
            (jw_byte*)dest_p + _nread1,
            rbp->rb_bufp,
            _nread2
        );
    }

    rbp->rb_rpos = (rbp->rb_rpos + _nread) % rbp->rb_bufsz;
    return _nread;
}

inline jw_ssize_t jw_ringbuf_write(
    jw_ringbuf_t   *rbp,
    const void     *src_p,
    jw_size_t       count
) {
    if (!rbp || !src_p) return -1L;

    jw_size_t _nwrite_max = (rbp->rb_bufsz - 1) - jw_ringbuf_length(rbp); // free space
    jw_size_t _nwrite = (count <= _nwrite_max) ? count : _nwrite_max;
    if (!_nwrite) return 0L;

    jw_size_t _rem = rbp->rb_bufsz - rbp->rb_wpos;
    jw_size_t _nwrite1 = (_nwrite <= _rem) ? _nwrite : _rem;
    memcpy(rbp->rb_bufp + rbp->rb_wpos, src_p, _nwrite1);

    jw_size_t _nwrite2 = _nwrite - _nwrite1;
    if (_nwrite2) {
        memcpy(
            rbp->rb_bufp,
            (jw_byte*)src_p + _nwrite1,
            _nwrite - _nwrite1
        );
    }

    rbp->rb_wpos = (rbp->rb_wpos + _nwrite) % rbp->rb_bufsz;
    return _nwrite;
}



