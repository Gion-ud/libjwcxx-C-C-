#pragma once
#include <jw/hidx.h>
#include <jw/align.h>
#include <string.h>
#include <jwcxx/strview.hxx>


namespace jwcxx {
using hash32_t = jw_hash32_fn_t;

class _hash_index;
struct hidx_slot_t;
struct hidx_bucket_t;
struct hidx_iter_t;

using hidx_bucket_iter_t = hidx_bucket_t *;
using hidx_slot_iter_t = hidx_slot_t *;
using hidx_bucket_citer_t = const hidx_bucket_t *;
using hidx_slot_citer_t = const hidx_slot_t *;

struct hidx_slot_t : private jw_hidx_slot_t {
    hidx_slot_t() noexcept : jw_hidx_slot_t() {}

    const jw_hash_index *_owner() const noexcept {
        return this->hs_hidx_p;
    }

    hidx_slot_iter_t prev() noexcept {
        return static_cast<hidx_slot_t *>(this->hs_prev_p);
    }

    hidx_slot_citer_t prev() const noexcept {
        return static_cast<const hidx_slot_t *>(this->hs_prev_p);
    }

    hidx_slot_iter_t next() noexcept {
        return static_cast<hidx_slot_t *>(this->hs_next_p);
    }

    hidx_slot_citer_t next() const noexcept {
        return static_cast<const hidx_slot_t *>(this->hs_next_p);
    }

    jw_u32 key_hash() const noexcept {
        return this->hs_key_hash;
    }

    jw_u32 key_size() const noexcept {
        return this->hs_key_size;
    }

    const void *key_ptr() const noexcept {
        return this->hs_key_p;
    }

    template<typename _Ty>
    _Ty &key() const noexcept {
        JW_PANIC_IF(sizeof(_Ty) > this->hs_key_size);
        JW_PANIC_IF(!jw_is_aligned((uintptr_t)this->key_ptr(), alignof(_Ty)));
        return *(_Ty*)this->key_ptr();
    }

    friend class _hash_index;
    friend struct hidx_iter_t;
    friend struct hidx_bucket_t;
};

struct hidx_bucket_t : private jw_hidx_bucket_t {
    hidx_bucket_t() noexcept : jw_hidx_bucket_t() {}
    hidx_slot_t *chain_head() noexcept {
        return static_cast<hidx_slot_t*>(this->bk_head_p);
    }
    const hidx_slot_t *chain_head() const noexcept {
        return static_cast<const hidx_slot_t*>(this->bk_head_p);
    }

    friend class _hash_index;
};

class _hash_index : private jw_hash_index {
    bool    m_is_init = false;
public:
    using slot_t = hidx_slot_t;
    using bucket_t = hidx_bucket_t;
    using bucket_iter_t = hidx_bucket_iter_t;
    using bucket_citer_t = hidx_bucket_citer_t;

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

    JW_DISABLE_COPY_AND_ASSIGN(_hash_index);

    bool is_init() const noexcept { return m_is_init; }

    void lock() noexcept { jw_hidx_lock(this); }
    void unlock() noexcept { jw_hidx_unlock(this); }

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

    bucket_iter_t begin() noexcept {
        return static_cast<bucket_t*>(jw_hidx_bucarr_begin(this));
    }
    bucket_iter_t end() noexcept {
        return static_cast<bucket_t*>(jw_hidx_bucarr_end(this));
    }

    bucket_citer_t begin() const noexcept {
        return static_cast<const bucket_t*>(jw_hidx_bucarr_begin(this));
    }
    bucket_citer_t end() const noexcept {
        return static_cast<const bucket_t*>(jw_hidx_bucarr_end(this));
    }

    jw_size_t bucket_count() const noexcept {
        return this->ht_bucket_cnt;
    }
    jw_size_t slot_count() const noexcept {
        return this->ht_slot_cnt;
    }

    friend struct hidx_iter_t;
};

using hidx_t = _hash_index;
using hash_index = _hash_index;

struct hidx_iter_t : private jw_hidx_iter_t {
    hidx_iter_t(hidx_t *hidx_p) noexcept : jw_hidx_iter_t() {
        jw_hidx_iter_init(this, hidx_p);
    }
    hidx_slot_t *iter_next() noexcept {
        return static_cast<hidx_slot_t*>(jw_hidx_iter_next(this));
    }
    void reset() noexcept {
        jw_hidx_iter_reset(this);
    }
    JW_DISABLE_COPY_AND_ASSIGN(hidx_iter_t)
};

}
