#pragma once

#include <jw/types.h>
#include <jw/compiler.h>
#include <jw/interface.h>


typedef uintptr_t jw_typeid_t; 

#ifdef __cplusplus
extern "C++" {
namespace jwcxx {
using type_id_t = jw_typeid_t;
}
}
#endif

#define JW_REG_STATIC_TYPEID(Type) \
JW_STATIC jw_typeid_t __jw_typeid_of_##Type() JW_NOEXCEPT {\
    static jw_byte _ch; \
    return (jw_typeid_t)(&_ch); \
}


#if defined(__cplusplus) && !defined(LIBJWCXX_USE_MANUAL_TYPEID)
#define jw_typeid_of(Type) jwcxx::__typeid_of<Type>()

extern "C++" {
namespace jwcxx {

template<typename _Ty>
inline type_id_t __typeid_of() noexcept {
    static jw_byte _ch;
    return reinterpret_cast<type_id_t>(&_ch);
}

}
}
#else

#define jw_typeid_of(Type) __jw_typeid_of_##Type()
#endif


LIBJWCXX_DECL_INTERFACE(jw_refcounted_iface) {
    LIBJWCXX_INTERFACE_DECL_DTOR(jw_refcounted_iface)
    LIBJWCXX_INTERFACE_DECL_METHOD(add_ref, int)
    LIBJWCXX_INTERFACE_DECL_METHOD(release, int)
    LIBJWCXX_INTERFACE_DECL_METHOD(query_interface, int,
        jw_typeid_t     type,
        void          **out_vobj_pp
    )
};

LIBJWCXX_DECL_INTERFACE(jw_objbase_iface) {
    LIBJWCXX_INTERFACE_DECL_DTOR(jw_objbase_iface)
    LIBJWCXX_INTERFACE_DECL_METHOD(destroy, int)
    LIBJWCXX_INTERFACE_DECL_METHOD(query_interface, int,
        jw_typeid_t     type,
        void          **out_vobj_pp
    )
};


