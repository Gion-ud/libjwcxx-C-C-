#pragma once
#include <jw/bst.h>
#include <jwcxx/span.hxx>
#include <jwcxx/array.hxx>
#include <jwcxx/vector.hxx>
#include <utility>

namespace jwcxx {

template<typename _Ty>
struct bst_node : public jw_bstidx_link_t {
    _Ty m_value = {};

    template<typename ..._Args>
    bst_node(_Args &&...args_rref) noexcept : // mandatory noexcept
        jw_bstidx_link_t(),
        m_value(std::forward<_Args>(args_rref)...) {}

    bst_node *next() noexcept {
        return (bst_node*)jw_bstidx_nodeln_next(this);
    }
    bst_node *prev() noexcept {
        return (bst_node*)jw_bstidx_nodeln_prev(this);
    }
    operator _Ty &() noexcept {
        return m_value;
    }
};

template<typename _Ty>
struct bst_compare_t;

using bst_link_t = jw_bstidx_link_t;

template<jw_size_t _N>
using bst_lnptrarr = array<bst_link_t *, _N>;

template<typename _Ty, typename _Compare = bst_compare_t<_Ty>>
struct bst_idx final : private jw_bstidx_t {
private:
    vector<bst_link_t *>    m_lnp_vec   = {};
    bool                    m_is_init   = false;

    static int _compare(const void *p1, const void *p2) noexcept {
        static _Compare s_compare = {};
        return s_compare(*(const _Ty*)p1, *(const _Ty*)p2);
    }

public:
    bool is_init() const noexcept { return m_is_init; }
    bst_idx() noexcept : jw_bstidx_t() {
        m_is_init = (!jw_bstidx_init(this, &_compare));
    }
    bst_idx(const bst_idx &) = delete;
    bst_idx &operator=(const bst_idx &) = delete;
    ~bst_idx() noexcept {
        if (m_is_init)
            jw_bstidx_cleanup(this);
    }
    bst_link_t *link_node(bst_link_t *node_p) noexcept {
        return jw_bstidx_link_node(this, node_p);
    }

/*
    bool unlink_node(link_t *node_p) noexcept {
        return (!jw_bstidx_unlink_node(this, node_p));
    }
*/

    bst_node<_Ty> *find(const _Ty &elem_ref) const noexcept {
        return (bst_node<_Ty>*)jw_bstidx_find(this, &elem_ref);
    }

    bst_node<_Ty> *lower_bound(const _Ty &elem_ref) const noexcept {
        return (bst_node<_Ty>*)jw_bstidx_lower_bound(this, &elem_ref);
    }

    bst_node<_Ty> *upper_bound(const _Ty &elem_ref) const noexcept {
        return (bst_node<_Ty>*)jw_bstidx_upper_bound(this, &elem_ref);
    }

    bst_node<_Ty> *first_node() noexcept {
        return (bst_node<_Ty>*)jw_bstidx_first_nodeln(this);
    }
    bst_node<_Ty> *last_node() noexcept {
        return (bst_node<_Ty>*)jw_bstidx_last_nodeln(this);
    }

    bool rebuild(const jwcxx::span<bst_link_t*> &lnptrs_span_ref) noexcept {
        return (!jw_bstidx_rebuild(this, lnptrs_span_ref.data(), lnptrs_span_ref.length()));
    }

    template<jw_size_t _N>
    bool rebuild(bst_lnptrarr<_N> &lnptrarr_ref) noexcept {
        return (!jw_bstidx_rebuild(this, lnptrarr_ref, _N));
    }
};



}