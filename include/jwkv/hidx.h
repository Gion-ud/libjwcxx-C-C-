#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>
#include <jwkv/hash.h>
#include <jw/panic.h>
#include <jw/container_of.h>
#include <pthread.h>

#define JWKV_HIDX_DEFAULT_BUCKETC 4u

typedef struct _jwkv_hidx_slot_t jwkv_hidx_slot_t;
typedef struct _jwkv_hash_index jwkv_hash_index;

struct _jwkv_hidx_slot_t {
    jwkv_hash_index    *hs_hidx_p;
    jwkv_hidx_slot_t   *hs_prev_p;
    jwkv_hidx_slot_t   *hs_next_p;
    uint32_t            hs_key_hash;
    size_t              hs_key_size;
    const void         *hs_key_p;
};

typedef struct _jwkv_hidx_bucket_t {
    jwkv_hidx_slot_t   *bk_head_p;
} jwkv_hidx_bucket_t;

typedef struct _jwkv_hash_index {
    jwkv_hidx_bucket_t *ht_bucket_arr;      // [0]
    size_t              ht_bucket_cnt;      // [1]
    size_t              ht_slot_cnt;        // [2]
    jwkv_hash32_fn      ht_hash32_fn;       // [3]
    pthread_mutex_t     ht_mutex;           // [4]
    int                 ht_mutex_is_init;   // [5]
} jwkv_hash_index;

typedef struct _jwkv_hidx_bucket_iter_t {
    jwkv_hidx_bucket_t *it_cur_p;
    jwkv_hidx_bucket_t *it_end_p;   
} jwkv_hidx_bucket_iter_t;

#define JWKV_HIDX_MAKE_BUCKET_ITER(hidx_p) \
    (jwkv_hidx_bucket_iter_t) { \
        .it_cur_p = hidx_p->ht_bucket_arr, \
        .it_end_p = hidx_p->ht_bucket_arr + hidx_p->ht_bucket_cnt \
    }

#define JWKV_HIDX_BUCKET_ITER_NEXT(it_p) ((it_p)->it_cur_p++)
#define JWKV_HIDX_BUCKET_ITER_END(it_p) ((it_p)->it_end_p)

#define JWKV_HIDX_BUCKET_CHAIN_HEAD(buc_p) ((buc_p)->bk_head_p)
#define JWKV_HIDX_SLOT_NEXT(slot_p) ((slot_p)->hs_next_p)

extern int jwkv_hidx_init(
    jwkv_hash_index    *hidx_p,
    size_t              bucketc,
    jwkv_hash32_fn      hash32_fn
);
extern void jwkv_hidx_cleanup(jwkv_hash_index *hidx_p);

extern void jwkv_hidx_lock(jwkv_hash_index *hidx_p);
extern void jwkv_hidx_unlock(jwkv_hash_index *hidx_p);

/*
extern int jwkv_hidx_slot_init(
    jwkv_hidx_slot_t   *slot_p,
    jwkv_hash_index    *hidx_p, 
    const void         *key_p,
    size_t              key_size
);
extern void jwkv_hidx_slot_cleanup(jwkv_hidx_slot_t *slot_p);
extern int jwkv_hidx_link_slot(jwkv_hidx_slot_t *slot_p);
extern void jwkv_hidx_unlink_slot(jwkv_hidx_slot_t *slot_p);
*/

extern int jwkv_hidx_rehash(jwkv_hash_index *hidx_p, size_t new_bucketc);
extern int jwkv_hidx_insert(
    jwkv_hash_index    *hidx_p,
    jwkv_hidx_slot_t   *slot_p,
    const void         *key_p,
    size_t              key_size
);
extern jwkv_hidx_slot_t *jwkv_hidx_find(
    jwkv_hash_index    *hidx_p,
    const void         *key_p,
    size_t              key_size
);
extern void jwkv_hidx_erase(
    jwkv_hash_index    *hidx_p,
    jwkv_hidx_slot_t   *slot_p
);


#define JWKV_STRUCT_MEMBER_TYPE(Type, member) __typeof__(((Type*)0)->member)

#define jwkv_hidx_slot_container(slot_p, ContainerType, member) \
    jw_container_of(slot_p, ContainerType, member)

#define jwkv_hidx_slot_from_container(container_p, member) ({\
    jwkv_hidx_slot_t *__slot_p = (container_p)->member;\
    (void)(__slot_p);\
    (container_p)->member;\
})

#ifdef __cplusplus
}
#endif
