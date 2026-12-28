#pragma once

#include <jw/types.h>
#include <jw/compiler.h>

#ifdef __cplusplus

#define LIBJWCXX_INTERFACE_DECL_DTOR(iface_name) \
    virtual ~iface_name() JW_NOEXCEPT = default;\
    static void operator delete(void *ptr) JW_NOEXCEPT {\
        void **vptr = *(void***)ptr;\
        auto destroy = (void (*)(void *ptr))vptr[1];\
        destroy(ptr);\
    }

#define LIBJWCXX_INTERFACE_DECL_METHOD(method_name, ret_type, ...) \
    virtual ret_type method_name(__VA_ARGS__) JW_NOEXCEPT JW_PURE

#define LIBJWCXX_DECL_INTERFACE(iface_name) \
    struct iface_name

#else // __cplusplus
#define LIBJWCXX_INTERFACE_DECL_DTOR(iface_name) \
    void (*_cleanup)(void *_this) JW_NOEXCEPT;\
    void (*_destroy)(void *_this) JW_NOEXCEPT\

#define LIBJWCXX_INTERFACE_DECL_METHOD(method_name, ret_type, ...) \
    ret_type (*method_name)(void *_this,## __VA_ARGS__) JW_NOEXCEPT

#define LIBJWCXX_INTERFACE_VTABLE_TYPE(iface_name) struct iface_name##_vtable
#define LIBJWCXX_INTERFACE_VTBL_FULL(iface_name) struct iface_name##_vtable_full
#define LIBJWCXX_INTERFACE_DECL_FULL_VTBL(iface_name) \
    struct iface_name##_vtable_full {\
        ptrdiff_t   _off_to_top;    \
        const void *_rtti_p;        \
        LIBJWCXX_INTERFACE_VTABLE_TYPE(iface_name) _base; \
    };\

#define LIBJWCXX_DECL_INTERFACE(iface_name) \
    LIBJWCXX_INTERFACE_VTABLE_TYPE(iface_name); \
    struct iface_name {\
        const LIBJWCXX_INTERFACE_VTABLE_TYPE(iface_name) *vtbl_p; \
    };\
    struct iface_name##_vtable

#endif // __cplusplus

#ifndef _LIBJWCXX_NO_CUSTOM_KEYWORDS
#define interface JW_INTERFACE
#endif
