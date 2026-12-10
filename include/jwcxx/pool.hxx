#pragma once

#include <jwcxx/arena.hxx>
#include <jwcxx/allocator.hxx>
#include <jw/align.h>

namespace jwcxx {

template<
    typename    _Ty,
    size_t      _Align          = alignof(std::max_align_t),
    bool        _IsAutoGrowth   = true
>
struct dyn_slot_pool {
    static constexpr size_t     INIT_CAPACITY = 4UL;
    static constexpr uint32_t   INVAL_SLOT_IDX = uint32_t(-1);

    using slot_id_t = uint32_t;
    static constexpr auto _ValSize = sizeof(_Ty);
    
    struct slot_handle {
    private:
        slot_id_t       m_id        = INVAL_SLOT_IDX;
        dyn_slot_pool  *m_owner_p   = nullptr;
    public:
        slot_handle(dyn_slot_pool *owner_p, uint32_t id) noexcept : m_id(id), m_owner_p(owner_p) {}
        ~slot_handle() noexcept {
            if (m_id == INVAL_SLOT_IDX || !m_owner_p) return;
            m_owner_p->dealloc_slot(m_id);
            m_id = INVAL_SLOT_IDX;
        }
        slot_id_t release() noexcept {
            slot_id_t ret = m_id;
            m_id = INVAL_SLOT_IDX;
            return ret;
        }
        slot_id_t get() const noexcept { return m_id; }
        slot_handle(const slot_handle &) = delete;
        slot_handle &operator=(const slot_handle &) = delete;
    };

private:
    union Slot {
    alignas(_Align)
        uint8_t     s_value_storage[_ValSize];
        uint32_t    s_next_free_idx;

        uint32_t next_free_slot_idx() const noexcept { return s_next_free_idx; }
        void *value_storage() noexcept { return s_value_storage; }
    };

    static_assert(jw_is_pow2(_Align), "");
    static_assert(_Align >= alignof(_Ty), "");
    static_assert(jw_align_off(_ValSize, _Align) >= sizeof(Slot), "");

    static jwcxx::allocator<Slot> s_alloc;

    Slot       *m_slot_pool_p       = nullptr;
    uint32_t    m_slot_pool_size    = 0UL;
    uint32_t    m_free_head_idx     = INVAL_SLOT_IDX;
    bool        m_is_init           = false;

public:
    bool is_init() const noexcept { return m_is_init; }
    dyn_slot_pool(size_t slotc = INIT_CAPACITY) noexcept {
        if (!slotc) slotc = INIT_CAPACITY;
        m_slot_pool_p = s_alloc.allocate(slotc);
        if (!m_slot_pool_p) return;
        for (uint32_t i = 0u; i != slotc - 1; ++i)
            m_slot_pool_p[i].s_next_free_idx = i + 1;

        m_slot_pool_p[slotc - 1].s_next_free_idx = INVAL_SLOT_IDX;
        m_slot_pool_size    = slotc;
        m_free_head_idx     = 0u;
        m_is_init           = true;
    }
    ~dyn_slot_pool() noexcept {
        if (!m_is_init) return;
        s_alloc.deallocate(m_slot_pool_p, m_slot_pool_size);
        m_slot_pool_size    = 0u;
        m_free_head_idx     = INVAL_SLOT_IDX;
        m_is_init           = false;
    }
    dyn_slot_pool(const dyn_slot_pool &) = delete;
    dyn_slot_pool &operator=(const dyn_slot_pool &) = delete;
    dyn_slot_pool(dyn_slot_pool &&other_rr) noexcept :
        m_slot_pool_p(other_rr.m_slot_pool_p),
        m_slot_pool_size(other_rr.m_slot_pool_size),
        m_free_head_idx(other_rr.m_free_head_idx),
        m_is_init(other_rr.m_is_init)
    {
        other_rr.m_slot_pool_p      = nullptr;
        other_rr.m_slot_pool_size   = 0u;
        other_rr.m_free_head_idx    = INVAL_SLOT_IDX;
        other_rr.m_is_init          = false;
    }
    dyn_slot_pool &operator=(dyn_slot_pool &&other_rr) noexcept {
        if (this == &other_rr) return *this;
        this->~dyn_slot_pool();
        return *::new (this) dyn_slot_pool(std::move(other_rr));
    }
    bool reserve(size_t new_slotc) noexcept {
        jw_logger_logfmt(JWLOG_INFO "%u, %u", m_free_head_idx, m_slot_pool_size);
        JW_PANIC_IF(m_slot_pool_size < INIT_CAPACITY);
        if (new_slotc <= m_slot_pool_size) return true;

        Slot *new_slot_pool_p = s_alloc.allocate(new_slotc);
        if (!new_slot_pool_p) return false;

        memcpy(new_slot_pool_p, m_slot_pool_p, m_slot_pool_size * sizeof(Slot));
        for (size_t i = m_slot_pool_size; i != new_slotc - 1; ++i)
            new_slot_pool_p[i].s_next_free_idx = i + 1;
    
        new_slot_pool_p[new_slotc - 1].s_next_free_idx = m_free_head_idx;
        m_free_head_idx = m_slot_pool_size;

        s_alloc.deallocate(m_slot_pool_p, m_slot_pool_size);
        m_slot_pool_p       = new_slot_pool_p;
        m_slot_pool_size    = new_slotc;
        return true;
    }
    bool grow() noexcept {
        uint32_t new_slotc = m_slot_pool_size * 2;
        JW_PANIC_IF(new_slotc < m_slot_pool_size);
        return this->reserve(new_slotc);
    }
    slot_id_t alloc_slot() noexcept {
        if (m_free_head_idx == INVAL_SLOT_IDX) {
            if (_IsAutoGrowth) {
                bool rc = this->grow();
                if (!rc) return INVAL_SLOT_IDX;
            } else {
                return INVAL_SLOT_IDX;
            }
        }

        JW_PANIC_IF(m_free_head_idx >= m_slot_pool_size);
        slot_id_t idx = m_free_head_idx;
        Slot *slot_p = m_slot_pool_p + idx;
        m_free_head_idx = slot_p->next_free_slot_idx();
        return idx;
    }
    bool dealloc_slot(slot_id_t slot_idx) noexcept {
        JW_PANIC_IF(m_free_head_idx >= m_slot_pool_size);
        if (slot_idx >= m_slot_pool_size) return false;
        Slot *slot_p = m_slot_pool_p + slot_idx;
        slot_p->s_next_free_idx = m_free_head_idx;
        m_free_head_idx = slot_idx;
        return true;
    }
    void *get_slot_storage(slot_id_t slot_idx) noexcept {
        if (slot_idx >= m_slot_pool_size) return nullptr;
        return m_slot_pool_p[slot_idx].value_storage();
    }

    _Ty *get_slot_value_ptr(slot_id_t slot_idx) noexcept {
        static_assert(sizeof(_Ty) <= _ValSize, "");
        if (slot_idx >= m_slot_pool_size) return nullptr;
        return static_cast<_Ty*>(m_slot_pool_p[slot_idx].value_storage());
    }
};



}