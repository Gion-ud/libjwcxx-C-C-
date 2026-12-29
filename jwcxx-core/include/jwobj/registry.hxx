#pragma once

#include <jwobj/typereg.h>
#include <jwobj/objbase.hxx>
#include <memory>
//#include <typeinfo>

namespace jwcxx {

class type_list_iter {
private:
    const type_info    *it_head_p   = nullptr;
    const type_info    *it_curr_p   = nullptr;
public:
    type_list_iter(const type_info *head_tip) noexcept :
        it_head_p(head_tip), it_curr_p(head_tip) {}

    const type_info *next() noexcept {
        auto next_p = it_curr_p->next();
        it_curr_p = next_p;
        return next_p;
    }

    const type_info *prev() noexcept {
        auto prev_p = it_curr_p->prev();
        it_curr_p = prev_p;
        return prev_p;
    }

    const type_info *end() noexcept {
        return it_head_p;
    }
};

using type_registry = jwcxx_typereg_iface_t;

using tpreg_handle = std::unique_ptr<type_registry, decltype(&jwcxx_type_registry_destroy)>;
inline tpreg_handle create_type_registry() noexcept {
    return tpreg_handle(jwcxx_type_registry_create(), &jwcxx_type_registry_destroy);
}

}


#define jwcxx_register_type(regp, Type) ({\
    const jwcxx::type_info *__tip = \
        (regp)->add_type(#Type, jw_typeid_of(Type), 0);\
    __tip;\
})

#define jwcxx_global_tpreg jwcxx_get_global_registry()

#define jwcxx_register_type_global(Type) \
    jwcxx_register_type(jwcxx_global_tpreg, Type)


