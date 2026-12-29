#pragma once

#include <jw/types.h>
#include <jw/compiler.h>
#include <jw/list.h>

namespace jwcxx {

struct list_link : private jw_list_link_t {
    list_link() : jw_list_link_t() {
        jw_list_init(this);
    }

    ~list_link() noexcept {
        jw_list_unlink(this);
    }

    void unlink() noexcept {
        jw_list_unlink(this);
    }

    void link_head(list_link *lnp) noexcept {
        return jw_list_link_head(this, lnp);
    }

    void link_tail(list_link *lnp) noexcept {
        return jw_list_link_tail(this, lnp);
    }

    list_link *prev() noexcept {
        return static_cast<list_link*>(this->ll_prev_p);
    }

    list_link *next() noexcept {
        return static_cast<list_link*>(this->ll_next_p);
    }

    const list_link *prev() const noexcept {
        return static_cast<list_link*>(this->ll_prev_p);
    }

    const list_link *next() const noexcept {
        return static_cast<list_link*>(this->ll_next_p);
    }
};

using list = list_link;


}