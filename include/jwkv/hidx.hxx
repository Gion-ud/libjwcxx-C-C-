#pragma once
#include "hidx.h"
#include <string.h>
#include <jwcxx/strview.hxx>


namespace jwkv {
using hash32_t = jwkv_hash32_fn;

class hash_index : private jwkv_hash_index {
    bool    m_is_init = false;
public:
    using slot_t = jwkv_hidx_slot_t;
    using bucket_t = jwkv_hidx_bucket_t;
    static constexpr hash32_t s_hash32_fn = &jwcxx::hash32;
    static constexpr size_t DEFAULT_BUCKETC = JWKV_HIDX_DEFAULT_BUCKETC;

    hash_index(
        size_t          bucketc     = DEFAULT_BUCKETC,
        jwkv_hash32_fn  hash32_fn   = s_hash32_fn
    ) noexcept {
        int rc = jwkv_hidx_init(this, bucketc, hash32_fn);
        if (rc) return;
        m_is_init = true;
    }

    ~hash_index() noexcept {
        jwkv_hidx_cleanup(this);
    }

    hash_index(const hash_index &) noexcept = delete;
    hash_index &operator=(const hash_index &) noexcept = delete;

    bool is_init() const noexcept { return m_is_init; }

    void lock() noexcept { jwkv_hidx_lock(this); }
    void unlock() noexcept { jwkv_hidx_lock(this); }

    bool rehash(size_t new_bucketc) noexcept {
        return (!jwkv_hidx_rehash(this, new_bucketc));
    }

    bool insert(
        slot_t     *slot_p,
        const void *key_p,
        size_t      key_size
    ) noexcept {
        return (!jwkv_hidx_insert(this, slot_p, key_p, key_size));
    }
    bool insert(slot_t *slot_p, const jwcxx::buffer_view &key_ref) noexcept {
        return (!jwkv_hidx_insert(this, slot_p, key_ref.data(), key_ref.length()));
    }
    template<typename _Ty>
    bool insert(slot_t *slot_p, const _Ty &elem_ref) noexcept {
        return (!jwkv_hidx_insert(this, slot_p, &elem_ref, sizeof(_Ty)));
    }


    slot_t *find(const void *key_p, size_t key_size) noexcept {
        return (jwkv_hidx_find(this, key_p, key_size));
    }
    slot_t *find(const jwcxx::buffer_view &key_ref) noexcept {
        return (jwkv_hidx_find(this, key_ref.data(), key_ref.length()));
    }
    template<typename _Ty>
    slot_t *find(const _Ty &elem_ref) noexcept {
        return (jwkv_hidx_find(this, &elem_ref, sizeof(_Ty)));
    }


    void erase(slot_t *slot_p) noexcept {
        jwkv_hidx_erase(this, slot_p);
    }

    struct bucket_iter_t : private jwkv_hidx_bucket_iter_t {
        explicit bucket_iter_t(const hash_index *hidx_p) noexcept :
            jwkv_hidx_bucket_iter_t ({
                hidx_p->ht_bucket_arr,
                hidx_p->ht_bucket_arr + hidx_p->ht_bucket_cnt
            }) {}

        bucket_t *iter_next() noexcept {
            return JWKV_HIDX_BUCKET_ITER_NEXT(this);
        }
        const bucket_t *iter_begin() const noexcept {
            return JWKV_HIDX_BUCKET_ITER_END(this);
        }
        const bucket_t *iter_end() const noexcept {
            return JWKV_HIDX_BUCKET_ITER_END(this);
        }
    };

    bucket_iter_t make_bucket_iter() const noexcept {
        return bucket_iter_t(this);
    }

    static slot_t *bucket_slot_head(bucket_t *bucp) noexcept {
        return bucp->bk_head_p;
    }
    static slot_t *slot_next(slot_t *slotp) noexcept {
        return slotp->hs_next_p;
    }
    static slot_t *slot_prev(slot_t *slotp) noexcept {
        return slotp->hs_prev_p;
    }
};

}