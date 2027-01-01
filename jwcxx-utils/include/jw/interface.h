#pragma once

#include <jw/types.h>
#include <jw/compiler.h>

typedef void (*libjwcxx_destroy_fn_t)(void *ptr);

#ifdef __cplusplus
namespace jwcxx {
class type_info;
}
typedef jwcxx::type_info libjwcxx_rtti_t;
#else
typedef void libjwcxx_rtti_t;
#endif


JW_STATIC JW_MAYBE_UNUSED void **
libjwcxx_iface_get_vptr(void *ptr) JW_NOEXCEPT {
    return *(void***)ptr;
}

#define JW_IFACE_VIDX_OFF_TO_TOP    (-2)
#define JW_IFACE_VIDX_RTTI          (-1)
#define JW_IFACE_VIDX_D1            0
#define JW_IFACE_VIDX_D0            1

#define jw_iface_get_vptr libjwcxx_iface_get_vptr

JW_STATIC JW_MAYBE_UNUSED libjwcxx_rtti_t *
libjwcxx_iface_get_rtti_ptr(void *ptr) JW_NOEXCEPT {
    return (libjwcxx_rtti_t*)jw_iface_get_vptr(ptr)[JW_IFACE_VIDX_RTTI];
}

JW_STATIC JW_MAYBE_UNUSED libjwcxx_destroy_fn_t
libjwcxx_iface_get_cleanup_dtor(void *ptr) JW_NOEXCEPT {
    return (libjwcxx_destroy_fn_t)jw_iface_get_vptr(ptr)[JW_IFACE_VIDX_D1];
}

JW_STATIC JW_MAYBE_UNUSED libjwcxx_destroy_fn_t
libjwcxx_iface_get_destroy_dtor(void *ptr) JW_NOEXCEPT {
    return (libjwcxx_destroy_fn_t)jw_iface_get_vptr(ptr)[JW_IFACE_VIDX_D0];
}

#define jw_iface_get_rtti libjwcxx_iface_get_rtti_ptr
#define jw_iface_get_cleanup_fn libjwcxx_iface_get_cleanup_dtor
#define jw_iface_get_destroy_fn libjwcxx_iface_get_destroy_dtor


#if defined(__cplusplus) && !defined(LIBJWCXX_C_INTERFACE_IMPL)

#define LIBJWCXX_INTERFACE_DECL_DTOR(iface_name) \
    virtual ~iface_name() JW_NOEXCEPT = default;

#define LIBJWCXX_INTERFACE_DECL_OPDEL \
    static void operator delete(void *ptr) JW_NOEXCEPT {\
        auto destroy = libjwcxx_iface_get_destroy_dtor(ptr);\
        destroy(ptr);\
    }

#define LIBJWCXX_INTERFACE_DECL_METHOD(method_name, ret_type, ...) \
    virtual ret_type method_name(__VA_ARGS__) JW_NOEXCEPT JW_PURE;

#define LIBJWCXX_DECL_INTERFACE(iface_name) \
    struct iface_name

#else // __cplusplus

#define LIBJWCXX_INTERFACE_DECL_DTOR(iface_name) \
    void (*_cleanup)(void *_this) JW_NOEXCEPT;\
    void (*_destroy)(void *_this) JW_NOEXCEPT;\

#define LIBJWCXX_INTERFACE_DECL_OPDEL

#define LIBJWCXX_INTERFACE_DECL_METHOD(method_name, ret_type, ...) \
    ret_type (*method_name)(void *_this,## __VA_ARGS__) JW_NOEXCEPT;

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

#define JW_IFACE_DTOR LIBJWCXX_INTERFACE_DECL_DTOR
#define JW_IFACE_METHOD LIBJWCXX_INTERFACE_DECL_METHOD
#define JW_DECL_INTERFACE LIBJWCXX_DECL_INTERFACE

#ifndef _LIBJWCXX_NO_CUSTOM_KEYWORDS
#define interface JW_INTERFACE
#endif
