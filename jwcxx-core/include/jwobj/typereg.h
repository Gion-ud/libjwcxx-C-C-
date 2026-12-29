#pragma once

#include <jw/types.h>
#include <jwobj/objbase.h>
#include <jw/compiler.h>
#include <jw/interface.h>

#ifdef __cplusplus
JW_EXTERN_C {
#endif

enum {
    JWOBJREG_OK = 0,
    JWOBJREG_EEXIST,
    JWOBJREG_EPUTKEY,
    JWOBJREG_ENOENT,
    JWOBJREG_ENOMEM,
    JWOBJREG_EMUTEX,
    JWOBJREG_ELOCK,
    JWOBJREG_EUNLOCK
};

typedef struct jwcxx_typereg_iface_t jwcxx_typereg_iface_t;

JW_DECL_INTERFACE(jwcxx_typereg_iface_t) {
    JW_IFACE_DTOR(jwcxx_typereg_iface_t)
    JW_IFACE_METHOD(add_type, const libjwcxx_rtti_t *, 
        const char     *name,
        jw_typeid_t     id,
        uintptr_t       ctx
    )
    JW_IFACE_METHOD(del_type, int, jw_typeid_t id)
    JW_IFACE_METHOD(lookup, const libjwcxx_rtti_t *, jw_typeid_t id)
    JW_IFACE_METHOD(list_head, const libjwcxx_rtti_t *)
};

JW_EXPORT jwcxx_typereg_iface_t *jwcxx_get_global_registry() JW_NOEXCEPT; 
JW_EXPORT jwcxx_typereg_iface_t *jwcxx_type_registry_create() JW_NOEXCEPT;
JW_EXPORT void jwcxx_type_registry_destroy(jwcxx_typereg_iface_t *tregp) JW_NOEXCEPT;

#ifdef __cplusplus
}
#endif

