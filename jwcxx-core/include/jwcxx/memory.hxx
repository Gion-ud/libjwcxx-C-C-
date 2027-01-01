#pragma once

#include <jw/align.h>
#include <jwcxx/allocator.hxx>
#include <memory>


namespace jwcxx {

template<typename _Type>
struct _DefaultDeleter {
    void operator()(_Type *p) const noexcept {
        if (p) {
            p->~_Type();
            allocator<_Type>::operator delete(p);
        }
    }
};

template<typename _Type, typename _Deleter = _DefaultDeleter<_Type>>
using unique_ptr = typename std::unique_ptr<_Type, _Deleter>;

struct HeapMemoryDeleter {
    void operator()(void *p) const noexcept {
        if (p) std::free(p);
    }
};
using HeapMemoryHandle = typename std::unique_ptr<void, HeapMemoryDeleter>;


template<typename _Type, typename... _Args>
inline typename std::enable_if_t<
    !std::is_array_v<_Type>,
    unique_ptr<_Type>
> make_unique(_Args &&...args_rr) noexcept {
    allocator<_Type> alloc;
    _Type *ptr = alloc.allocate(1u);
    if (!ptr) return nullptr;
    return unique_ptr<_Type>(::new (ptr) _Type(std::forward<_Args>(args_rr)...));
}

inline HeapMemoryHandle make_unique_heap_memory(size_t size) noexcept {
    return HeapMemoryHandle(std::malloc(size));
}

template<size_t _Size, size_t _Align>
struct storage {
    static_assert(jw_is_pow2(_Align), "");
private:
    alignas(_Align) uint8_t m_buf[_Size] = {};
public:
    storage() noexcept : m_buf{} {}
    ~storage() noexcept = default;
    void *data() noexcept { return m_buf; }
    void *operator&() noexcept { return this->data(); }

    template<typename _Ty, typename... _Args>
    _Ty *construct(_Args &&...args_rr) noexcept {
        static_assert(sizeof(_Ty) <= _Size, "");
        static_assert(alignof(_Ty) <= _Align, "");
        return ::new (m_buf) _Ty(std::forward<_Args>(args_rr)...);
    }

    template<typename _Ty>
    void *destroy() noexcept {
        _Ty *p = static_cast<_Ty*>(this->data());
        p->~_Ty();
    }
};

template<size_t _Size, size_t _Align>
constexpr auto make_storage() noexcept {
    return storage<_Size, _Align>();
}
template<typename _Type>
constexpr auto make_storage() noexcept {
    return storage<sizeof(_Type), alignof(_Type)>();
}

}