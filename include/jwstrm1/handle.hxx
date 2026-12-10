#pragma once

#include <memory>
namespace jwstrm {

template<typename _Ty, typename _Deleter>
struct _unique_hndl : std::unique_ptr<_Ty, _Deleter> {
    using BaseType = std::unique_ptr<_Ty, _Deleter>;

    _unique_hndl(_Ty *strmp, const _Deleter &del_r) noexcept :
        BaseType(strmp, del_r) {};

    struct out_ptr {
        _unique_hndl   *m_owner_hp  = nullptr;
        _Ty            *m_ptr       = nullptr;

        out_ptr(_unique_hndl *owner_hp) noexcept :
            m_owner_hp(owner_hp), m_ptr(owner_hp->get()) {}

        operator _Ty**() noexcept { return &m_ptr; }
        ~out_ptr() noexcept { m_owner_hp->reset(m_ptr); }
    };

    out_ptr operator&() noexcept { return this; }
};

template<typename _Ty>
struct _stream_deleter {
    void operator()(_Ty *p) const noexcept {
        if (p)
            p->close();
    }
};

template<typename _Ty>
struct _unique_strm_hndl : std::unique_ptr<_Ty, _stream_deleter<_Ty>> {
    using _BaseType = std::unique_ptr<_Ty, _stream_deleter<_Ty>>;

    _unique_strm_hndl() noexcept : _BaseType(nullptr) {};
    _unique_strm_hndl(_Ty *strmp) noexcept : _BaseType(strmp) {};

    struct out_ptr {
        _unique_strm_hndl  *m_owner_hp  = nullptr;
        _Ty                *m_ptr       = nullptr;

        out_ptr(_unique_strm_hndl *owner_hp) noexcept :
            m_owner_hp(owner_hp), m_ptr(owner_hp->get()) {}

        operator _Ty**() noexcept { return &m_ptr; }
        ~out_ptr() noexcept { m_owner_hp->reset(m_ptr); }
    };

    out_ptr operator&() noexcept { return this; }
};

}