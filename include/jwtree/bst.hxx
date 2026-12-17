#pragma once
#include <jwtree/bst.h>
#include <jwcxx/span.hxx>
#include <utility>

namespace jwtree {

template<typename _Ty>
struct bst_node : public jwtree_bst_link_t {
    _Ty m_value = {};

    template<typename ..._Args>
    bst_node(_Args &&...args_rref) noexcept :
        jwtree_bst_link_t(),
        m_value(std::forward<_Args>(args_rref)...) {}

    bst_node *next() noexcept {
        return (bst_node*)jwtree_bst_nodeln_next(this);
    }
    bst_node *link_prev() noexcept {
        return (bst_node*)jwtree_bst_nodeln_prev(this);
    }
};

struct bst : private jwtree_bst_t {
    using compare_t = jwtree_compare_fn;
    using link_t = jwtree_bst_link_t;
private:
    bool    m_is_init = false;
public:
    bool is_init() const noexcept { return m_is_init; }
    bst(const compare_t cmp) noexcept : jwtree_bst_t() {
        m_is_init = (!jwtree_bst_init(this, cmp));
    }
    bst(const bst &) = delete;
    bst &operator=(const bst &) = delete;
    ~bst() noexcept {
        if (m_is_init)
            jwtree_bst_cleanup(this);
    }
    link_t *link_node(link_t *node_p) noexcept {
        return jwtree_bst_link_node(this, node_p);
    }

/*
    bool unlink_node(link_t *node_p) noexcept {
        return (!jwtree_bst_unlink_node(this, node_p));
    }
*/

    link_t *find(const void *data) const noexcept {
        return jwtree_bst_find(this, data);
    }
    template<typename _Ty>
    bst_node<_Ty> *find(const _Ty &elem_ref) const noexcept {
        return (bst_node<_Ty>*)jwtree_bst_find(this, &elem_ref);
    }

    link_t *lower_bound(const void *data) const noexcept {
        return jwtree_bst_lower_bound(this, data);
    }
    template<typename _Ty>
    bst_node<_Ty> *lower_bound(const _Ty &elem_ref) const noexcept {
        return (bst_node<_Ty>*)jwtree_bst_lower_bound(this, &elem_ref);
    }

    link_t *upper_bound(const void *data) const noexcept {
        return jwtree_bst_lower_bound(this, data);
    }
    template<typename _Ty>
    bst_node<_Ty> *upper_bound(const _Ty &elem_ref) const noexcept {
        return (bst_node<_Ty>*)jwtree_bst_lower_bound(this, &elem_ref);
    }

    static link_t *link_next(link_t *lnp) noexcept {
        return jwtree_bst_nodeln_next(lnp);
    }
    static link_t *link_prev(link_t *lnp) noexcept {
        return jwtree_bst_nodeln_prev(lnp);
    }
    link_t *first_link() noexcept {
        return jwtree_bst_first_nodeln(this);
    }
    link_t *last_link() noexcept {
        return jwtree_bst_last_nodeln(this);
    }

    template<typename _Ty>
    bst_node<_Ty> *first_node() noexcept {
        return (bst_node<_Ty>*)jwtree_bst_first_nodeln(this);
    }
    template<typename _Ty>
    bst_node<_Ty> *last_node() noexcept {
        return (bst_node<_Ty>*)jwtree_bst_last_nodeln(this);
    }

    bool rebuild(const jwcxx::span<link_t*> &lnptrs_span_ref) noexcept {
        return (!jwtree_bst_rebuild(this, lnptrs_span_ref.data(), lnptrs_span_ref.length()));
    }
};



}