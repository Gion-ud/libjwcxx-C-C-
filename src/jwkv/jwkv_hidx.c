#include <jwkv/hidx.h>
#include <stdlib.h>
#include <string.h>
#include <jw/align.h>
#include <jw/panic.h>

JW_EXPORT int jwkv_hidx_init(
    jwkv_hash_index    *hidx_p,
    size_t              bucketc,
    jwkv_hash32_fn      hash32_fn
) {
    JW_PANIC_IF(!hidx_p || !hash32_fn);
    memset(hidx_p, 0, sizeof(*hidx_p));
    if (bucketc < JWKV_HIDX_DEFAULT_BUCKETC)
        bucketc = JWKV_HIDX_DEFAULT_BUCKETC;

    if (pthread_mutex_init(&hidx_p->ht_mutex, NULL)) {
        return -1;
    }
    hidx_p->ht_mutex_is_init = 1;

    jwkv_hidx_bucket_t *buc_arr = (jwkv_hidx_bucket_t *)malloc(bucketc * sizeof(*buc_arr));
    if (!buc_arr) goto fail;

    for (uint32_t i = 0u; i != bucketc; ++i)
        buc_arr[i].bk_head_p = NULL;

    hidx_p->ht_bucket_arr   = buc_arr;
    hidx_p->ht_bucket_cnt   = bucketc;
    hidx_p->ht_slot_cnt     = 0UL;
    hidx_p->ht_hash32_fn    = hash32_fn;

    return 0;
fail:
    jwkv_hidx_cleanup(hidx_p);
    return -1;
}

JW_EXPORT void jwkv_hidx_cleanup(jwkv_hash_index *hidx_p) {
    JW_PANIC_IF(!hidx_p);
    free(hidx_p->ht_bucket_arr);
    if (hidx_p->ht_mutex_is_init)
        pthread_mutex_destroy(&hidx_p->ht_mutex);

    memset(hidx_p, 0, sizeof(*hidx_p));
}

JW_EXPORT void jwkv_hidx_lock(jwkv_hash_index *hidx_p) {
    JW_PANIC_IF(!hidx_p);
    pthread_mutex_lock(&hidx_p->ht_mutex);
}
JW_EXPORT void jwkv_hidx_unlock(jwkv_hash_index *hidx_p) {
    JW_PANIC_IF(!hidx_p);
    pthread_mutex_unlock(&hidx_p->ht_mutex);
}


static inline void _jwkv_hidx_link_slot_impl(
    jwkv_hidx_slot_t   *slot_p,
    jwkv_hidx_bucket_t *buc_p,
    size_t             *out_slotc_p
) {
    slot_p->hs_prev_p = NULL;
    slot_p->hs_next_p = buc_p->bk_head_p;
    if (buc_p->bk_head_p) buc_p->bk_head_p->hs_prev_p = slot_p;
    buc_p->bk_head_p = slot_p;

    ++*out_slotc_p;
}
static inline void _jwkv_hidx_unlink_slot_impl(
    jwkv_hidx_slot_t   *slot_p,
    jwkv_hidx_bucket_t *buc_p,
    size_t             *out_slotc_p
) {
    if (slot_p->hs_prev_p) slot_p->hs_prev_p->hs_next_p = slot_p->hs_next_p;
    else buc_p->bk_head_p = slot_p->hs_next_p;

    if (slot_p->hs_next_p) slot_p->hs_next_p->hs_prev_p = slot_p->hs_prev_p;
    slot_p->hs_prev_p = NULL;
    slot_p->hs_next_p = NULL;
    --*out_slotc_p;
}

int jwkv_hidx_rehash(jwkv_hash_index *hidx_p, size_t new_bucketc) {
    JW_PANIC_IF(!hidx_p);
    JW_PANIC_IF(hidx_p->ht_bucket_cnt < JWKV_HIDX_DEFAULT_BUCKETC);
    JW_PANIC_IF(!hidx_p->ht_bucket_arr);

    if (new_bucketc < JWKV_HIDX_DEFAULT_BUCKETC)
        new_bucketc = JWKV_HIDX_DEFAULT_BUCKETC;

    jwkv_hidx_bucket_t *new_buc_arr =
        (jwkv_hidx_bucket_t *)malloc(new_bucketc * sizeof(*new_buc_arr));

    if (!new_buc_arr) return -1;

    for (size_t i = 0UL; i != new_bucketc; ++i)
        new_buc_arr[i].bk_head_p = NULL;

    size_t new_slotc = 0UL;
    size_t old_slotc = hidx_p->ht_slot_cnt;
    for (size_t buci = 0UL; buci != hidx_p->ht_bucket_cnt; ++buci) {
        jwkv_hidx_bucket_t *old_buc_p = hidx_p->ht_bucket_arr + buci;
        jwkv_hidx_slot_t *slot_p = hidx_p->ht_bucket_arr[buci].bk_head_p;

        while (slot_p) {
            jwkv_hidx_slot_t *next_slot_p = slot_p->hs_next_p;
            jwkv_hidx_bucket_t *new_buc_p = new_buc_arr + slot_p->hs_key_hash % new_bucketc;

            _jwkv_hidx_unlink_slot_impl(slot_p, old_buc_p, &old_slotc);
            _jwkv_hidx_link_slot_impl(slot_p, new_buc_p, &new_slotc);

            slot_p = next_slot_p;
        }
    }
    JW_PANIC_IF(new_slotc != hidx_p->ht_slot_cnt || old_slotc);

    free(hidx_p->ht_bucket_arr);
    hidx_p->ht_bucket_arr   = new_buc_arr;
    hidx_p->ht_bucket_cnt   = new_bucketc;

    return 0;
}

static void _jwkv_hidx_slot_init(
    jwkv_hidx_slot_t   *slot_p,
    jwkv_hash32_fn      hash32,
    const void         *key_p,
    size_t              key_size
) {
    slot_p->hs_hidx_p   = NULL;
    slot_p->hs_prev_p   = NULL;
    slot_p->hs_next_p   = NULL;
    slot_p->hs_key_hash = hash32(key_p, key_size);
    slot_p->hs_key_size = key_size;
    slot_p->hs_key_p    = key_p;
}
static void _jwkv_hidx_slot_cleanup(jwkv_hidx_slot_t *slot_p) {
    JW_PANIC_IF(slot_p->hs_prev_p || slot_p->hs_next_p);
    memset(slot_p, 0, sizeof(*slot_p));    
}

#define JWKV_HIDX_LOAD_FACTOR 0.75f

static int _jwkv_hidx_link_slot(jwkv_hash_index *hidx_p, jwkv_hidx_slot_t *slot_p) {
    JW_PANIC_IF(!hidx_p || !slot_p);
    JW_PANIC_IF(
        slot_p->hs_hidx_p || slot_p->hs_prev_p || slot_p->hs_next_p
    );

    slot_p->hs_hidx_p = hidx_p;
    if (hidx_p->ht_slot_cnt >= hidx_p->ht_bucket_cnt * JWKV_HIDX_LOAD_FACTOR) {
        int rc = jwkv_hidx_rehash(hidx_p, hidx_p->ht_bucket_cnt * 2);
        if (rc) return -1;
    }

    jwkv_hidx_bucket_t *buc_p =
        &hidx_p->ht_bucket_arr[slot_p->hs_key_hash % hidx_p->ht_bucket_cnt];

    _jwkv_hidx_link_slot_impl(slot_p, buc_p, &hidx_p->ht_slot_cnt);
    return 0;
}
static void _jwkv_hidx_unlink_slot(jwkv_hidx_slot_t *slot_p) {
    JW_PANIC_IF(!slot_p || !slot_p->hs_hidx_p || !slot_p->hs_hidx_p->ht_slot_cnt);
    jwkv_hash_index *hidx_p = slot_p->hs_hidx_p;
    jwkv_hidx_bucket_t *buc_p =
        &hidx_p->ht_bucket_arr[slot_p->hs_key_hash % hidx_p->ht_bucket_cnt];

    _jwkv_hidx_unlink_slot_impl(slot_p, buc_p, &hidx_p->ht_slot_cnt);
}

int jwkv_hidx_insert(
    jwkv_hash_index    *hidx_p,
    jwkv_hidx_slot_t   *slot_p,
    const void         *key_p,
    size_t              key_size
) {
    JW_PANIC_IF(!hidx_p || !slot_p);
    _jwkv_hidx_slot_init(slot_p, hidx_p->ht_hash32_fn, key_p, key_size);
    return (_jwkv_hidx_link_slot(hidx_p, slot_p)) ? -1 : 0;
}

jwkv_hidx_slot_t *jwkv_hidx_find(
    jwkv_hash_index    *hidx_p,
    const void         *key_p,
    size_t              key_size
) {
    JW_PANIC_IF(!hidx_p);
    if (!key_p || !key_size) return NULL;

    uint32_t key_hash = hidx_p->ht_hash32_fn(key_p, key_size);
    jwkv_hidx_bucket_t *buc_p = &hidx_p->ht_bucket_arr[key_hash % hidx_p->ht_bucket_cnt];
    jwkv_hidx_slot_t *slot_p = buc_p->bk_head_p;

    while (slot_p) {
        JW_PANIC_IF(slot_p->hs_hidx_p != hidx_p);
        if (
            slot_p->hs_key_hash == key_hash &&
            slot_p->hs_key_size == key_size &&
            memcmp(key_p, slot_p->hs_key_p, key_size) == 0
        ) {
            return slot_p;
        }
        slot_p = slot_p->hs_next_p;
    }

    return NULL;
}

void jwkv_hidx_erase(
    jwkv_hash_index    *hidx_p,
    jwkv_hidx_slot_t   *slot_p
) {
    JW_PANIC_IF(!hidx_p || !slot_p);
    JW_PANIC_IF(slot_p->hs_hidx_p != hidx_p);
    _jwkv_hidx_unlink_slot(slot_p);
    _jwkv_hidx_slot_cleanup(slot_p);
}

