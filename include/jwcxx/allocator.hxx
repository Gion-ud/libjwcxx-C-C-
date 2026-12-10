#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <new>
#include <utility>

//#include <bits/allocator.h>

namespace jwcxx {

template<typename _Type>
struct allocator {
    using value_type = _Type;

    static void *operator new(size_t size) noexcept { return std::malloc(size); }
    static void operator delete(void *ptr) noexcept { std::free(ptr); }

    value_type *allocate(size_t count) noexcept {
        if (count > SIZE_MAX / sizeof(value_type)) return nullptr;
        return static_cast<value_type*>(this->operator new(sizeof(value_type) * count));
    }
    void deallocate(value_type *ptr, size_t) noexcept { this->operator delete(ptr); }
    void *malloc(size_t size) noexcept { return this->operator new(size); }
    void free(void *ptr) noexcept { return this->operator delete(ptr); }
};

template<typename _Ty, typename _Uy>
bool operator==(
    const allocator<_Ty> &,
    const allocator<_Uy> &
) noexcept {
    return true;
}

template<class _Ty, class _Uy>
bool operator!=(
    const allocator<_Ty> &,
    const allocator<_Uy> &
) noexcept {
    return false;
}

template<typename _Type, typename... _Args>
_Type *new_object(_Args &&...args_rr) noexcept {
    void *mem = std::malloc(sizeof(_Type));
    if (!mem) return nullptr;
    return ::new (mem) _Type(std::forward<_Args>(args_rr)...);
}

template<typename _Type>
void delete_object(_Type *obj_p) noexcept {
    if (!obj_p) return;
    obj_p->~_Type();
    std::free(obj_p);
}

template<typename _Type>
_Type *new_array(size_t count) noexcept {
    void *mem = std::malloc(sizeof(_Type) * count);
    if (!mem) return nullptr;
    return ::new (mem) _Type[count];
}

template<typename _Type>
void delete_array(_Type *arr_p, size_t count) noexcept {
    if (!arr_p) return;
    for (size_t i = 0UL; i != count; ++i) {
        arr_p[i].~_Type();
    }
    std::free(arr_p);
}


}

// fuck std::bad_alloc

/*
void *operator new(size_t size) { return std::malloc(size); }
void operator delete(void *ptr) { std::free(ptr); }
void *operator new[](size_t size) { return std::malloc(size); }
void operator delete[](void *ptr) { std::free(ptr); }
void operator delete(void *ptr, size_t) { std::free(ptr); }
void operator delete[](void *ptr, size_t) { std::free(ptr); }
*/


