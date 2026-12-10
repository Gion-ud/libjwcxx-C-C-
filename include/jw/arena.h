#pragma once

#include <jw/types.h>
#include <jw/panic.h>


#define JW_DECL_ALIGNED_STORAGE(name, size, align) \
jw_byte name[size] __attribute__((aligned(align)))


#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#define jw_off_to_ptr(T, base, off) ((T*)((char*)(base) + (off)))

#define JW_NULL_IDX32 ((uint32_t)-1)

typedef struct _jw_arena_t {
    jw_uoff_t   a_pos;
    jw_uoff_t   a_size;
    jw_size_t   a_align;
    jw_byte    *a_buf;
} jw_arena_t;
typedef jw_arena_t jw_dyn_arena_t;

#define jw_arena_length(arena_p) (arena_p)->a_pos 
#define jw_arena_capacity(arena_p) (arena_p)->a_size
#define jw_arena_data(arena_p) (arena_p)->a_buf 

//#define JWARENA_INIT_SIZE     sizeof(max_align_t)
#define JWARENA_ALIGN_DEFAULT   sizeof(uint32_t)

extern void jw_arena_init(
    jw_arena_t *arena_p,
    void       *buf_p,
    jw_uoff_t   size,
    jw_size_t   align
);
extern void jw_arena_reset(jw_arena_t *arena_p);
extern void jw_arena_cleanup(jw_arena_t *arena_p);
extern void *jw_arena_alloc_aligned(
    jw_arena_t *arena_p,
    jw_size_t   size,
    jw_size_t   align,
    jw_size_t  *out_size_p,
    jw_uoff_t  *out_off_p
);
extern void *jw_arena_allocate(
    jw_arena_t *arena_p,
    jw_size_t   size,
    jw_uoff_t  *out_off_p
);
extern jw_off_t jw_arena_get_ptr_off(
    const jw_arena_t   *arena_p,
    const void         *ptr
);
extern void *jw_arena_off_to_ptr(
    const jw_arena_t   *arena_p,
    jw_off_t            off
);

extern int jw_dyn_arena_init(
    jw_dyn_arena_t *arena_p,
    jw_size_t       size,
    jw_size_t       align
);
extern void jw_dyn_arena_reset(jw_arena_t *arena_p);
extern void jw_dyn_arena_cleanup(jw_arena_t *arena_p);
extern int jw_dyn_arena_reserve(jw_arena_t *arena_p, jw_size_t new_size);
extern void *jw_dyn_arena_alloc_aligned(
    jw_arena_t *arena_p,
    jw_size_t   size,
    jw_size_t   align,
    jw_size_t  *out_size_p,
    jw_uoff_t  *out_off_p
);
extern void *jw_dyn_arena_allocate(
    jw_arena_t *arena_p,
    jw_size_t   size,
    jw_uoff_t  *out_off_p
);



//#define _JWARENA_IMPL

#ifdef _JWARENA_IMPL
#include <jw/align.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

inline void jw_arena_init(
    jw_arena_t *arena_p,
    void       *bufp,
    jw_size_t   size,
    jw_size_t   align
) {
    JW_PANIC_IF(!arena_p);
    JW_PANIC_IF(!jw_is_pow2(align));

    arena_p->a_pos      = 0UL;
    arena_p->a_size     = size;
    arena_p->a_align    = align;
    arena_p->a_buf      = (jw_byte*)bufp;
}

inline void jw_arena_reset(jw_arena_t *arena_p) {
    JW_PANIC_IF(!arena_p);
    arena_p->a_pos = 0UL;
}

inline void jw_arena_cleanup(jw_arena_t *arena_p) {
    JW_PANIC_IF(!arena_p);
    memset(arena_p, 0, sizeof(*arena_p));
}

#define _JWARENA_PANIC_IF_NOT_VALID(arena_p) \
do {\
    assert(arena_p);\
    assert((arena_p)->a_buf);\
    assert(jw_is_pow2((arena_p)->a_align));\
    assert(jw_is_aligned((arena_p)->a_pos, (arena_p)->a_align));\
    assert((arena_p)->a_pos <= (arena_p)->a_size);\
} while(0)

inline void *jw_arena_alloc_aligned(
    jw_arena_t *arena_p,
    jw_size_t   size,
    jw_size_t   align,
    jw_size_t  *out_size_p,
    jw_uoff_t  *out_off_p
) {
    if (!size) return NULL;
    _JWARENA_PANIC_IF_NOT_VALID(arena_p);
    JW_PANIC_IF(align && !jw_is_pow2(align));
    if (align < arena_p->a_align) align = arena_p->a_align;

    size_t off_aligned  = jw_align_off(arena_p->a_pos, align);
    size_t size_aligned = jw_align_off(size, align);
    size_t new_arena_len = off_aligned + size_aligned;

    if (new_arena_len > arena_p->a_size) return NULL;
    uint8_t *ptr = (uint8_t *)(arena_p->a_buf + off_aligned);
    arena_p->a_pos = new_arena_len;
    if (out_size_p) *out_size_p = size_aligned;
    if (out_off_p) *out_off_p = off_aligned;

    return ptr;
}

inline void *jw_arena_allocate(
    jw_arena_t *arena_p,
    jw_size_t   size,
    jw_uoff_t  *out_off_p
) {
    return jw_arena_alloc_aligned(arena_p, size, 0u, NULL, out_off_p);
}

inline jw_off_t jw_arena_get_ptr_off(
    const jw_arena_t   *arena_p,
    const void         *ptr
) {
    _JWARENA_PANIC_IF_NOT_VALID(arena_p);
    uintptr_t addr = (uintptr_t)ptr;
    return (
        !addr ||
        !jw_is_aligned(addr, arena_p->a_align) ||
        addr < (uintptr_t)arena_p->a_buf ||
        addr >= (uintptr_t)arena_p->a_buf + arena_p->a_pos
    ) ? -1L : (char*)ptr - (char*)arena_p->a_buf;
}

inline void *jw_arena_off_to_ptr(
    const jw_arena_t   *arena_p,
    jw_off_t            off
) {
    _JWARENA_PANIC_IF_NOT_VALID(arena_p);
    return (
        off < 0L ||
        off > (ptrdiff_t)arena_p->a_pos ||
        !jw_is_aligned((size_t)off, arena_p->a_align)
    ) ? NULL : (char*)arena_p->a_buf + off;
}

inline int jw_dyn_arena_init(
    jw_dyn_arena_t *arena_p,
    jw_size_t       size,
    jw_size_t       align
) {
    JW_PANIC_IF(!arena_p);
    JW_PANIC_IF(!jw_is_pow2(align));
    void *buf_p = malloc(size);
    if (!buf_p) return -1;
    jw_arena_init(arena_p, buf_p, size, align);
    return 0;
}
inline void jw_dyn_arena_reset(jw_arena_t *arena_p) { jw_arena_reset(arena_p); }
inline void jw_dyn_arena_cleanup(jw_arena_t *arena_p) {
    void *buf_p = arena_p->a_buf;
    jw_arena_cleanup(arena_p);
    free(buf_p);
}
inline int jw_dyn_arena_reserve(jw_arena_t *arena_p, jw_size_t new_size) {
    _JWARENA_PANIC_IF_NOT_VALID(arena_p);
    jw_size_t old_size = arena_p->a_size;
    if (new_size <= old_size) return 0;
    uint8_t *new_buf = (uint8_t*)realloc(arena_p->a_buf, new_size);
//  JW_PANIC_IF(!new_buf);
    if (!new_buf) return -1;
    arena_p->a_size = new_size;
    arena_p->a_buf = new_buf;
    memset((char*)new_buf + old_size, 0, new_size - old_size);
    return 0;
}
inline void *jw_dyn_arena_alloc_aligned(
    jw_arena_t *arena_p,
    jw_size_t   size,
    jw_size_t   align,
    jw_size_t  *out_size_p,
    jw_uoff_t  *out_off_p
) {
    if (!size) return NULL;
    _JWARENA_PANIC_IF_NOT_VALID(arena_p);
    JW_PANIC_IF(align && !jw_is_pow2(align));
    if (align < arena_p->a_align) align = arena_p->a_align;

    size_t off_aligned  = jw_align_off(arena_p->a_pos, align);
    size_t size_aligned = jw_align_off(size, align);
    size_t new_arena_len = off_aligned + size_aligned;

    if (new_arena_len > arena_p->a_size)  {
        size_t new_size = (new_arena_len < arena_p->a_size * 2)
            ? arena_p->a_size * 2 : new_arena_len;

        int rc = jw_dyn_arena_reserve(arena_p, new_size);
    //  JW_PANIC_IF(rc);
        if (rc) return NULL;
    }

    uint8_t *ptr = (uint8_t *)(arena_p->a_buf + off_aligned);
    arena_p->a_pos = new_arena_len;
    if (out_size_p) *out_size_p = size_aligned;
    if (out_off_p) *out_off_p = off_aligned;

    return ptr;
}

inline void *jw_dyn_arena_allocate(
    jw_arena_t *arena_p,
    jw_size_t   size,
    jw_size_t  *out_off_p
) {
    return jw_dyn_arena_alloc_aligned(arena_p, size, 0u, NULL, out_off_p);
}



#endif // _JWARENA_IMPL

#ifdef __cplusplus
}
#endif // __cplusplus

