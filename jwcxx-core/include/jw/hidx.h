#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <jw/types.h>
#include <jw/hash.h>
#include <jw/panic.h>
#include <jw/container_of.h>
#include <pthread.h>

#define JW_HIDX_DEFAULT_BUCKETC 4u

typedef struct _jw_hidx_slot_t jw_hidx_slot_t;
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
} jw_hidx_bucket_t;

typedef struct _jw_hash_index {
    jw_hidx_bucket_t   *ht_bucket_arr;      // [0]
    size_t              ht_bucket_cnt;      // [1]
    size_t              ht_slot_cnt;        // [2]
    jw_hash32_fn_t      ht_hash32_fn;       // [3]
    pthread_mutex_t     ht_mutex;           // [4]
    int                 ht_mutex_is_init;   // [5]
} jw_hash_index;

typedef struct _jw_hidx_bucket_iter_t {
    jw_hidx_bucket_t   *it_begin_p;
    jw_hidx_bucket_t   *it_curr_p;
    jw_hidx_bucket_t   *it_end_p;   
} jw_hidx_bucket_iter_t;

#define JW_HIDX_MAKE_BUCKET_ITER(hidx_p) \
    { \
        .it_begin_p = (hidx_p)->ht_bucket_arr, \
        .it_curr_p  = (hidx_p)->ht_bucket_arr, \
        .it_end_p   = (hidx_p)->ht_bucket_arr + hidx_p->ht_bucket_cnt \
    }

#define JW_HIDX_BUCKET_ITER_BEGIN(it_p) ((it_p)->it_curr_p)
#define JW_HIDX_BUCKET_ITER_NEXT(it_p) ((it_p)->it_curr_p++)
#define JW_HIDX_BUCKET_ITER_END(it_p) ((it_p)->it_end_p)

#define JW_HIDX_BUCKET_CHAIN_HEAD(buc_p) ((buc_p)->bk_head_p)
#define JW_HIDX_SLOT_NEXT(slot_p) ((slot_p)->hs_next_p)

JW_EXPORT int jw_hidx_init(
    jw_hash_index  *hidx_p,
    size_t          bucketc,
    jw_hash32_fn_t  hash32_fn
);
JW_EXPORT void jw_hidx_cleanup(jw_hash_index *hidx_p);

JW_EXPORT void jw_hidx_lock(jw_hash_index *hidx_p);
JW_EXPORT void jw_hidx_unlock(jw_hash_index *hidx_p);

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

JW_EXPORT int jw_hidx_rehash(jw_hash_index *hidx_p, size_t new_bucketc);
JW_EXPORT int jw_hidx_insert(
    jw_hash_index  *hidx_p,
    jw_hidx_slot_t *slot_p,
    const void     *key_p,
    size_t          key_size
);
JW_EXPORT jw_hidx_slot_t *jw_hidx_find(
    jw_hash_index  *hidx_p,
    const void     *key_p,
    size_t          key_size
);
JW_EXPORT void jw_hidx_erase(
    jw_hash_index  *hidx_p,
    jw_hidx_slot_t *slot_p
);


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
