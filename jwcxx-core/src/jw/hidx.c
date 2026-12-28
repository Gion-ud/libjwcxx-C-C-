#include <jw/hidx.h>
#include <stdlib.h>
#include <string.h>
#include <jw/align.h>
#include <jw/panic.h>

JW_EXPORT int jw_hidx_init(
    jw_hash_index  *hidx_p,
    size_t          bucketc,
    jw_hash32_fn_t     hash32_fn
) {
    JW_PANIC_IF(!hidx_p || !hash32_fn);
    memset(hidx_p, 0, sizeof(*hidx_p));
    if (bucketc < JW_HIDX_DEFAULT_BUCKETC)
        bucketc = JW_HIDX_DEFAULT_BUCKETC;

    if (pthread_mutex_init(&hidx_p->ht_mutex, NULL)) {
        return -1;
    }
    hidx_p->ht_mutex_is_init = 1;

    jw_hidx_bucket_t *buc_arr = (jw_hidx_bucket_t *)malloc(bucketc * sizeof(*buc_arr));
    if (!buc_arr) goto fail;

    for (uint32_t i = 0u; i != bucketc; ++i)
        buc_arr[i].bk_head_p = NULL;

    hidx_p->ht_bucket_arr   = buc_arr;
    hidx_p->ht_bucket_cnt   = bucketc;
    hidx_p->ht_slot_cnt     = 0UL;
    hidx_p->ht_hash32_fn    = hash32_fn;

    return 0;
fail:
    jw_hidx_cleanup(hidx_p);
    return -1;
}

JW_EXPORT void jw_hidx_cleanup(jw_hash_index *hidx_p) {
    JW_PANIC_IF(!hidx_p);
    free(hidx_p->ht_bucket_arr);
    if (hidx_p->ht_mutex_is_init)
        pthread_mutex_destroy(&hidx_p->ht_mutex);

    memset(hidx_p, 0, sizeof(*hidx_p));
}

JW_EXPORT void jw_hidx_lock(jw_hash_index *hidx_p) {
    JW_PANIC_IF(!hidx_p);
    pthread_mutex_lock(&hidx_p->ht_mutex);
}
JW_EXPORT void jw_hidx_unlock(jw_hash_index *hidx_p) {
    JW_PANIC_IF(!hidx_p);
    pthread_mutex_unlock(&hidx_p->ht_mutex);
}


static inline void _jw_hidx_link_slot_impl(
    jw_hidx_slot_t     *slot_p,
    jw_hidx_bucket_t   *buc_p,
    size_t             *out_slotc_p
) {
    slot_p->hs_prev_p = NULL;
    slot_p->hs_next_p = buc_p->bk_head_p;
    if (buc_p->bk_head_p) buc_p->bk_head_p->hs_prev_p = slot_p;
    buc_p->bk_head_p = slot_p;

    ++*out_slotc_p;
}
static inline void _jw_hidx_unlink_slot_impl(
    jw_hidx_slot_t     *slot_p,
    jw_hidx_bucket_t   *buc_p,
    size_t             *out_slotc_p
) {
    if (slot_p->hs_prev_p) slot_p->hs_prev_p->hs_next_p = slot_p->hs_next_p;
    else buc_p->bk_head_p = slot_p->hs_next_p;

    if (slot_p->hs_next_p) slot_p->hs_next_p->hs_prev_p = slot_p->hs_prev_p;
    slot_p->hs_prev_p = NULL;
    slot_p->hs_next_p = NULL;
    --*out_slotc_p;
}

int jw_hidx_rehash(jw_hash_index *hidx_p, size_t new_bucketc) {
    JW_PANIC_IF(!hidx_p);
    JW_PANIC_IF(hidx_p->ht_bucket_cnt < JW_HIDX_DEFAULT_BUCKETC);
    JW_PANIC_IF(!hidx_p->ht_bucket_arr);

    if (new_bucketc < JW_HIDX_DEFAULT_BUCKETC)
        new_bucketc = JW_HIDX_DEFAULT_BUCKETC;

    jw_hidx_bucket_t *new_buc_arr =
        (jw_hidx_bucket_t *)malloc(new_bucketc * sizeof(*new_buc_arr));

    if (!new_buc_arr) return -1;

    for (size_t i = 0UL; i != new_bucketc; ++i)
        new_buc_arr[i].bk_head_p = NULL;

    size_t new_slotc = 0UL;
    size_t old_slotc = hidx_p->ht_slot_cnt;
    for (size_t buci = 0UL; buci != hidx_p->ht_bucket_cnt; ++buci) {
        jw_hidx_bucket_t *old_buc_p = hidx_p->ht_bucket_arr + buci;
        jw_hidx_slot_t *slot_p = hidx_p->ht_bucket_arr[buci].bk_head_p;

        while (slot_p) {
            jw_hidx_slot_t *next_slot_p = slot_p->hs_next_p;
            jw_hidx_bucket_t *new_buc_p = new_buc_arr + slot_p->hs_key_hash % new_bucketc;

            _jw_hidx_unlink_slot_impl(slot_p, old_buc_p, &old_slotc);
            _jw_hidx_link_slot_impl(slot_p, new_buc_p, &new_slotc);

            slot_p = next_slot_p;
        }
    }
    JW_PANIC_IF(new_slotc != hidx_p->ht_slot_cnt || old_slotc);

    free(hidx_p->ht_bucket_arr);
    hidx_p->ht_bucket_arr   = new_buc_arr;
    hidx_p->ht_bucket_cnt   = new_bucketc;

    return 0;
}

static void _jw_hidx_slot_init(
    jw_hidx_slot_t     *slot_p,
    jw_hash32_fn_t      hash32,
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
static void _jw_hidx_slot_cleanup(jw_hidx_slot_t *slot_p) {
    JW_PANIC_IF(slot_p->hs_prev_p || slot_p->hs_next_p);
    memset(slot_p, 0, sizeof(*slot_p));    
}

#define JW_HIDX_LOAD_FACTOR 0.75f

static int _jw_hidx_link_slot(jw_hash_index *hidx_p, jw_hidx_slot_t *slot_p) {
    JW_PANIC_IF(!hidx_p || !slot_p);
    JW_PANIC_IF(
        slot_p->hs_hidx_p || slot_p->hs_prev_p || slot_p->hs_next_p
    );

    slot_p->hs_hidx_p = hidx_p;
    if (hidx_p->ht_slot_cnt >= hidx_p->ht_bucket_cnt * JW_HIDX_LOAD_FACTOR) {
        int rc = jw_hidx_rehash(hidx_p, hidx_p->ht_bucket_cnt * 2);
        if (rc) return -1;
    }

    jw_hidx_bucket_t *buc_p =
        &hidx_p->ht_bucket_arr[slot_p->hs_key_hash % hidx_p->ht_bucket_cnt];

    _jw_hidx_link_slot_impl(slot_p, buc_p, &hidx_p->ht_slot_cnt);
    return 0;
}
static void _jw_hidx_unlink_slot(jw_hidx_slot_t *slot_p) {
    JW_PANIC_IF(!slot_p || !slot_p->hs_hidx_p || !slot_p->hs_hidx_p->ht_slot_cnt);
    jw_hash_index *hidx_p = slot_p->hs_hidx_p;
    jw_hidx_bucket_t *buc_p =
        &hidx_p->ht_bucket_arr[slot_p->hs_key_hash % hidx_p->ht_bucket_cnt];

    _jw_hidx_unlink_slot_impl(slot_p, buc_p, &hidx_p->ht_slot_cnt);
}

int jw_hidx_insert(
    jw_hash_index      *hidx_p,
    jw_hidx_slot_t     *slot_p,
    const void         *key_p,
    size_t              key_size
) {
    JW_PANIC_IF(!hidx_p || !slot_p);
    _jw_hidx_slot_init(slot_p, hidx_p->ht_hash32_fn, key_p, key_size);
    return (_jw_hidx_link_slot(hidx_p, slot_p)) ? -1 : 0;
}

jw_hidx_slot_t *jw_hidx_find(
    jw_hash_index  *hidx_p,
    const void     *key_p,
    size_t          key_size
) {
    JW_PANIC_IF(!hidx_p);
    if (!key_p || !key_size) return NULL;

    uint32_t key_hash = hidx_p->ht_hash32_fn(key_p, key_size);
    jw_hidx_bucket_t *buc_p = &hidx_p->ht_bucket_arr[key_hash % hidx_p->ht_bucket_cnt];
    jw_hidx_slot_t *slot_p = buc_p->bk_head_p;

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

void jw_hidx_erase(
    jw_hash_index  *hidx_p,
    jw_hidx_slot_t *slot_p
) {
    JW_PANIC_IF(!hidx_p || !slot_p);
    JW_PANIC_IF(slot_p->hs_hidx_p != hidx_p);
    _jw_hidx_unlink_slot(slot_p);
    _jw_hidx_slot_cleanup(slot_p);
}

void jw_hidx_iter_init(jw_hidx_iter_t *itp, jw_hidx_t *htp) JW_NOEXCEPT {
    JW_PANIC_IF(!itp || !htp);
    itp->it_hidx_p  = htp;
    itp->it_bucit   = jw_hidx_bucarr_begin(itp->it_hidx_p) - 1;
    itp->it_slotit  = nullptr;
}

void jw_hidx_iter_reset(jw_hidx_iter_t *itp) JW_NOEXCEPT {
    JW_PANIC_IF(!itp);
    itp->it_bucit   = jw_hidx_bucarr_begin(itp->it_hidx_p) - 1;
    itp->it_slotit  = nullptr;
}

jw_hidx_slot_iter_t jw_hidx_iter_next(jw_hidx_iter_t *itp) JW_NOEXCEPT {
    JW_PANIC_IF(!itp);

    if (!itp->it_slotit) {
        if (itp->it_bucit == jw_hidx_bucarr_end(itp->it_hidx_p))
            return nullptr;

        while (1) {
            if (++itp->it_bucit == jw_hidx_bucarr_end(itp->it_hidx_p))
                return nullptr;

            if (jw_hidx_bucket_chain_head(itp->it_bucit)) {
                itp->it_slotit = jw_hidx_bucket_chain_head(itp->it_bucit);
                break;
            }
        }
    }

    jw_hidx_slot_iter_t curr_it = itp->it_slotit;
    itp->it_slotit = jw_hidx_slot_next(itp->it_slotit);
    return curr_it;
}

