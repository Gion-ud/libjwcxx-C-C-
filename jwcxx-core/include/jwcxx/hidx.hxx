#pragma once
#include <jw/hidx.h>
#include <string.h>
#include <jwcxx/strview.hxx>


namespace jwcxx {
using hash32_t = jw_hash32_fn_t;

class _hash_index;
struct hidx_slot_t : public jw_hidx_slot_t {
    hidx_slot_t() noexcept : jw_hidx_slot_t() {}

    const jw_hash_index *_owner() const noexcept {
        return this->hs_hidx_p;
    }

    hidx_slot_t *prev() noexcept {
        return static_cast<hidx_slot_t *>(this->hs_prev_p);
    }

    const hidx_slot_t *prev() const noexcept {
        return static_cast<const hidx_slot_t *>(this->hs_prev_p);
    }

    hidx_slot_t *next() noexcept {
        return static_cast<hidx_slot_t *>(this->hs_next_p);
    }

    const hidx_slot_t *next() const noexcept {
        return static_cast<const hidx_slot_t *>(this->hs_next_p);
    }

    jw_u32 key_hash() const noexcept {
        return this->hs_key_hash;
    }

    jw_u32 key_size() const noexcept {
        return this->hs_key_size;
    }

    const void *get_key() const noexcept {
        return this->hs_key_p;
    }

    friend class _hash_index;
};

class _hash_index : private jw_hash_index {
    bool    m_is_init = false;
public:
    using slot_t = hidx_slot_t;
    using bucket_t = jw_hidx_bucket_t;
    static constexpr hash32_t s_hash32_fn = &jwcxx::hash32;
    static constexpr size_t DEFAULT_BUCKETC = JW_HIDX_DEFAULT_BUCKETC;

    _hash_index(
        size_t          bucketc     = DEFAULT_BUCKETC,
        jw_hash32_fn_t  hash32_fn   = s_hash32_fn
    ) noexcept {
        int rc = jw_hidx_init(this, bucketc, hash32_fn);
        if (rc) return;
        m_is_init = true;
    }

    ~_hash_index() noexcept {
        jw_hidx_cleanup(this);
    }

    _hash_index(const _hash_index &) noexcept = delete;
    _hash_index &operator=(const _hash_index &) noexcept = delete;

    bool is_init() const noexcept { return m_is_init; }

    void lock() noexcept { jw_hidx_lock(this); }
    void unlock() noexcept { jw_hidx_lock(this); }

    bool rehash(size_t new_bucketc) noexcept {
        return (!jw_hidx_rehash(this, new_bucketc));
    }

    bool insert(
        slot_t     *slot_p,
        const void *key_p,
        size_t      key_size
    ) noexcept {
        return (!jw_hidx_insert(this, slot_p, key_p, key_size));
    }
    bool insert(slot_t *slot_p, const jwcxx::buffer_view &key_ref) noexcept {
        return (!jw_hidx_insert(this, slot_p, key_ref.data(), key_ref.length()));
    }
    template<typename _Ty>
    bool insert(slot_t *slot_p, const _Ty &elem_ref) noexcept {
        return (!jw_hidx_insert(this, slot_p, &elem_ref, sizeof(_Ty)));
    }


    slot_t *find(const void *key_p, size_t key_size) noexcept {
        return static_cast<slot_t*>(jw_hidx_find(this, key_p, key_size));
    }
    slot_t *find(const jwcxx::buffer_view &key_ref) noexcept {
        return static_cast<slot_t*>(jw_hidx_find(this, key_ref.data(), key_ref.length()));
    }
    template<typename _Ty>
    slot_t *find(const _Ty &elem_ref) noexcept {
        return static_cast<slot_t*>(jw_hidx_find(this, &elem_ref, sizeof(_Ty)));
    }


    void erase(slot_t *slot_p) noexcept {
        jw_hidx_erase(this, slot_p);
    }

    struct bucket_iter_t : private jw_hidx_bucket_iter_t {
        explicit bucket_iter_t(const _hash_index *hidx_p) noexcept :
            jw_hidx_bucket_iter_t(JW_HIDX_MAKE_BUCKET_ITER(hidx_p)) {}

        bucket_t *iter_next() noexcept {
            return JW_HIDX_BUCKET_ITER_NEXT(this);
        }
        bucket_t *iter_begin() const noexcept {
            return JW_HIDX_BUCKET_ITER_BEGIN(this);
        }
        bucket_t *iter_end() const noexcept {
            return JW_HIDX_BUCKET_ITER_END(this);
        }
    };

    bucket_iter_t make_bucket_iter() const noexcept {
        return bucket_iter_t(this);
    }

    static slot_t *bucket_chain_head(bucket_t *bucp) noexcept {
        return static_cast<slot_t*>(bucp->bk_head_p);
    }

    jw_hash_index *operator&() noexcept {
        return this;
    }
};

using hidx = _hash_index;

}
