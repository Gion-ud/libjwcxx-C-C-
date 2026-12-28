#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <jw/types.h>
#include <jw/compiler.h>
#include <jw/hash.h>
#include <jw/panic.h>
#include <jw/container_of.h>
#include <pthread.h>

#define JW_HIDX_DEFAULT_BUCKETC 4u

typedef struct _jw_hidx_slot_t jw_hidx_slot_t, *jw_hidx_slot_iter_t;
typedef struct _jw_hash_index jw_hash_index;

struct _jw_hidx_slot_t {
    jw_hash_index      *hs_hidx_p;
    jw_hidx_slot_t     *hs_prev_p;
    jw_hidx_slot_t     *hs_next_p;
    uint32_t            hs_key_hash;
    size_t              hs_key_size;
    const void         *hs_key_p;
};

typedef struct _jw_hidx_bucket_t {
    jw_hidx_slot_t   *bk_head_p;
} jw_hidx_bucket_t, *jw_hidx_bucket_iter_t;

typedef struct _jw_hash_index {
    jw_hidx_bucket_t   *ht_bucket_arr;      // [0]
    size_t              ht_bucket_cnt;      // [1]
    size_t              ht_slot_cnt;        // [2]
    jw_hash32_fn_t      ht_hash32_fn;       // [3]
    pthread_mutex_t     ht_mutex;           // [4]
    int                 ht_mutex_is_init;   // [5]
} jw_hash_index;

typedef jw_hash_index jw_hidx_t;

#define jw_hidx_get_bucket_arr(hidx_p) ((hidx_p)->ht_bucket_arr)
#define jw_hidx_bucket_count(hidx_p) ((hidx_p)->ht_bucket_cnt)

#define jw_hidx_bucarr_begin(hidx_p) ((hidx_p)->ht_bucket_arr)
#define jw_hidx_bucarr_end(hidx_p) ((hidx_p)->ht_bucket_arr + (hidx_p)->ht_bucket_cnt)

#define jw_hidx_for_each_bucket(hidx_p, bucp) \
    for (\
        bucp = jw_hidx_bucarr_begin(hidx_p); \
        bucp != jw_hidx_bucarr_end(hidx_p); \
        ++bucp \
    )

#define jw_hidx_bucket_chain_head(buc_p) ((buc_p)->bk_head_p)
#define jw_hidx_slot_prev(slot_p) ((slot_p)->hs_prev_p)
#define jw_hidx_slot_next(slot_p) ((slot_p)->hs_next_p)

JW_EXPORT int jw_hidx_init(
    jw_hash_index  *hidx_p,
    size_t          bucketc,
    jw_hash32_fn_t  hash32_fn
) JW_NOEXCEPT;
JW_EXPORT void jw_hidx_cleanup(jw_hash_index *hidx_p) JW_NOEXCEPT;

JW_EXPORT void jw_hidx_lock(jw_hash_index *hidx_p) JW_NOEXCEPT;
JW_EXPORT void jw_hidx_unlock(jw_hash_index *hidx_p) JW_NOEXCEPT;

/*
extern int jw_hidx_slot_init(
    jw_hidx_slot_t   *slot_p,
    jw_hash_index    *hidx_p, 
    const void         *key_p,
    size_t              key_size
);
extern void jw_hidx_slot_cleanup(jw_hidx_slot_t *slot_p);
extern int jw_hidx_link_slot(jw_hidx_slot_t *slot_p);
extern void jw_hidx_unlink_slot(jw_hidx_slot_t *slot_p);
*/

JW_EXPORT int jw_hidx_rehash(jw_hash_index *hidx_p, size_t new_bucketc) JW_NOEXCEPT;
JW_EXPORT int jw_hidx_insert(
    jw_hash_index  *hidx_p,
    jw_hidx_slot_t *slot_p,
    const void     *key_p,
    size_t          key_size
) JW_NOEXCEPT;
JW_EXPORT jw_hidx_slot_t *jw_hidx_find(
    jw_hash_index  *hidx_p,
    const void     *key_p,
    size_t          key_size
) JW_NOEXCEPT;
JW_EXPORT void jw_hidx_erase(
    jw_hash_index  *hidx_p,
    jw_hidx_slot_t *slot_p
) JW_NOEXCEPT;


typedef struct _jw_hidx_iter_t jw_hidx_iter_t;
struct _jw_hidx_iter_t {
    jw_hash_index          *it_hidx_p;
    jw_hidx_bucket_iter_t   it_bucit;
    jw_hidx_slot_iter_t     it_slotit;
};

JW_EXPORT void jw_hidx_iter_init(jw_hidx_iter_t *itp, jw_hidx_t *htp) JW_NOEXCEPT;
JW_EXPORT void jw_hidx_iter_reset(jw_hidx_iter_t *itp) JW_NOEXCEPT;
JW_EXPORT jw_hidx_slot_iter_t jw_hidx_iter_next(jw_hidx_iter_t *itp) JW_NOEXCEPT;


#define jw_hidx_slot_container(slot_p, ContainerType, member) \
    jw_container_of(slot_p, ContainerType, member)

#define jw_hidx_slot_from_container(container_p, member) ({\
    jw_hidx_slot_t *__slot_p = (container_p)->member;\
    (void)(__slot_p);\
    (container_p)->member;\
})

#ifdef __cplusplus
}
#endif
