#pragma once

#include <jw/types.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#ifndef O_BINARY
#define O_BINARY 0
#endif
#ifndef O_TEXT
#define O_TEXT 0
#endif

#ifdef _WIN32
static inline int fsync(int fd) {
    return _commit(fd);
}
#endif

typedef jw_memblock_t jw_mmap_handle;

typedef int jw_file_desc_t;
#define JW_INVAL_FILENO (-1)

static inline jw_file_desc_t jw_open_file(const char *filename, int oflag) { return open(filename, oflag, 0644); }
static inline jw_file_desc_t jw_fsync(int fd) { return fsync(fd); }
static inline int jw_close_file(jw_file_desc_t fd) { return close(fd); }
static inline off_t jw_file_size_fd(int fd) {
    struct stat st;
    return (fstat(fd, &st) < 0) ? -1L : st.st_size;
}

extern ssize_t jw_read_full(jw_file_desc_t fd, void *dest_p, size_t count);
extern ssize_t jw_write_full(jw_file_desc_t fd, const void *src_p, size_t count);

typedef struct jw_file_mapper_t {
    int     mf_fd;
    void   *mf_addr;
    size_t  mf_size;
} jw_file_mapper_t;

#define jw_fmpr_fileno(mpr_p) (mpr_p)->mf_fd
#define jw_fmpr_addr(mpr_p) (mpr_p)->mf_addr
#define jw_fmpr_size(mpr_p) (mpr_p)->mf_size

extern int jw_fmpr_open(
    jw_file_mapper_t   *mpr_p,
    const char         *filename,
    int                 oflags,
    int                 prot
);
extern void jw_fmpr_close(jw_file_mapper_t *mpr_p);
extern int jw_mmap(
    jw_mmap_handle *hndl_p,
    size_t          size,
    int             prot,
    int             flags,
    jw_file_desc_t  fd
);
extern void jw_munmap(jw_mmap_handle *hndl_p);


//#define _JW_FILEIO_IMPL

#ifdef _JW_FILEIO_IMPL
#include <errno.h>
#include <stdio.h>

inline int jw_mmap(
    jw_mmap_handle *hndl_p,
    size_t          size,
    int             prot,
    int             flags,
    jw_file_desc_t  fd
) {
    if (!hndl_p || !size || fd < 0) return -1;
    hndl_p->mb_addr = MAP_FAILED;
    hndl_p->mb_size = 0UL;
    void *addr = mmap(NULL, size, prot, flags, fd, 0L);
    if (addr == MAP_FAILED) { perror("mmap"); return -1; }
    hndl_p->mb_addr = addr;
    hndl_p->mb_size = size;
    return 0;
}

inline void jw_munmap(jw_mmap_handle *hndl_p) {
    if (!hndl_p || hndl_p->mb_addr == MAP_FAILED || !hndl_p->mb_addr) return;
    if (munmap(hndl_p->mb_addr, hndl_p->mb_size) < 0) perror("munmap");
    hndl_p->mb_addr = MAP_FAILED;
    hndl_p->mb_size = 0UL;
}

inline int jw_fmpr_open(
    jw_file_mapper_t   *mpr_p,
    const char         *filename,
    int                 oflags,
    int                 prot
) {
    if (!mpr_p || !filename) return -1;

    mpr_p->mf_fd    = -1;
    mpr_p->mf_addr  = MAP_FAILED;
    mpr_p->mf_size  = 0UL;

    mpr_p->mf_fd = open(filename, oflags, 0644);
    if (mpr_p->mf_fd < 0) { perror("open"); goto failed; }

    struct stat st;
    if (fstat(mpr_p->mf_fd, &st) < 0) { perror("fstat"); goto failed; }
    mpr_p->mf_size = st.st_size;

    mpr_p->mf_addr = mmap(
        NULL,
        mpr_p->mf_size,
        prot,
        MAP_SHARED | MAP_FILE,
        mpr_p->mf_fd,
        0L
    );
    if (mpr_p->mf_addr == MAP_FAILED) { perror("mmap"); goto failed; }

    return 0;
failed:
    jw_fmpr_close(mpr_p);
    return -1;
}

inline void jw_fmpr_close(jw_file_mapper_t *mpr_p) {
    if (mpr_p->mf_addr != MAP_FAILED) {
        if (munmap(mpr_p->mf_addr, mpr_p->mf_size) < 0) perror("munmap");
    }
    if (mpr_p->mf_fd != -1) { if (close(mpr_p->mf_fd) < 0) perror("close"); }
    mpr_p->mf_fd    = -1;
    mpr_p->mf_addr  = MAP_FAILED;
    mpr_p->mf_size  = 0UL;    
}

inline jw_ssize_t jw_read_full(jw_file_desc_t fd, void *dest_p, jw_size_t count) {
    jw_size_t _nread_total = 0UL;
    jw_char *_dest_p = (jw_char *)dest_p;

    while (_nread_total < count) {
        jw_ssize_t _nread =
            read(fd, _dest_p + _nread_total, count - _nread_total);

        if (_nread < 0L) {
            if (errno == EINTR) continue;
            return -1L;
        }
        if (!_nread) break;

        _nread_total += _nread;
    }

    return (jw_ssize_t)_nread_total;
}


inline ssize_t jw_write_full(jw_file_desc_t fd, const void *src_p, size_t count) {
    jw_size_t _nwritten_total = 0UL;
    const jw_char *_src_p = (const jw_char *)src_p;

    while (_nwritten_total < count) {
        jw_ssize_t _nwritten =
            write(fd, _src_p + _nwritten_total, count - _nwritten_total);

        if (_nwritten < 0L) {
            if (errno == EINTR) continue;
            return -1L;
        }
        if (!_nwritten) {
            errno = EIO;
            return -1L;
        }

        _nwritten_total += _nwritten;
    }

    return (jw_ssize_t)_nwritten_total;
}

#endif

