#pragma once
#define LIBJWCXX_TYPEIDOF_USE_TEMPLATE
#include <atomic>
#include <jwobj/objbase.h>

namespace jwcxx {

struct rc_objbase_iface : jw_refcounted_iface {
    template<typename _Ty>
    _Ty *cast_to() noexcept {
        _Ty *objp = nullptr;
        int rc = this->query_interface(jw_typeid_of(_Ty), (void **)objp);
        return (rc) ? nullptr : objp;
    }
};

struct objbase_iface : jw_objbase_iface {
    template<typename _Ty>
    _Ty *cast_to() noexcept {
        _Ty *objp = nullptr;
        int rc = this->query_interface(jw_typeid_of(_Ty), (void **)objp);
        return (rc) ? nullptr : objp;
    }
};

class JW_EXPORT type_info {
protected:
    type_info() noexcept = default;
public:
    virtual ~type_info() = default;
    const char *name() const noexcept;
    type_id_t id() const noexcept;
    uint32_t hash() const noexcept;

    const type_info *prev() const noexcept;
    const type_info *next() const noexcept;

    JW_DISABLE_COPY_AND_ASSIGN(type_info)
};

struct _rc_objbase_impl {
protected:
    std::atomic<int>    m_refcnt = {};

    _rc_objbase_impl() noexcept = default;

public:
    virtual ~_rc_objbase_impl() noexcept = default;

    int add_ref() noexcept {
        m_refcnt.fetch_add(1, std::memory_order_relaxed);
        return m_refcnt;
    }

    int release() noexcept {
        m_refcnt.fetch_sub(1, std::memory_order_relaxed);
        if (m_refcnt == 0) delete this;
        return m_refcnt;
    }
};



}