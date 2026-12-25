#include <jw/bst.h>
#include <jw/panic.h>
#include <string.h>

int jw_bstidx_init(
    jw_bstidx_t        *bstp,
    jwtree_compare_fn   cmp
) {
    if (!bstp || !cmp) return -1;
    bstp->bt_root_p     = nullptr;
    bstp->bt_min_p      = nullptr;
    bstp->bt_max_p      = nullptr;
    bstp->bt_compare    = cmp;

    return 0;
}

void jw_bstidx_cleanup(jw_bstidx_t *bstp) {
    if (!bstp) return;
    memset(bstp, 0, sizeof(*bstp));
}

static jw_bstidx_link_t *
_jw_bstidx_find_insert_parent(
    const jw_bstidx_t  *bstp,
    const void         *data,
    jw_bstidx_link_t  **out_target_pp
) {
    if (!bstp) return nullptr;
    if (out_target_pp) *out_target_pp = nullptr;
    jw_bstidx_link_t *curr_p = bstp->bt_root_p;
    jw_bstidx_link_t *parent_p = nullptr;

    while (curr_p) {
        parent_p = curr_p;
        const void *curr_data = jw_bstidx_get_data_from_link(curr_p);

        int cmp_res = bstp->bt_compare(data, curr_data);
        if (cmp_res < 0) {
            curr_p = curr_p->bl_left_p;
        } else if (cmp_res > 0) {
            curr_p = curr_p->bl_right_p;
        } else {
            if (out_target_pp)
                *out_target_pp = parent_p;

            break;
        }
    }
    return parent_p;
}

jw_bstidx_link_t *jw_bstidx_link_node(
    jw_bstidx_t        *bstp,
    jw_bstidx_link_t   *node_p
) {
    if (!bstp || !node_p) return nullptr;
    jw_bstidx_link_t *parent_p = nullptr;
    jw_bstidx_link_t *target_p = nullptr;

    parent_p = _jw_bstidx_find_insert_parent(bstp, node_p + 1, &target_p);
    if (target_p) return target_p;

    node_p->bl_parent_p   = nullptr;
    node_p->bl_left_p     = nullptr;
    node_p->bl_right_p    = nullptr;

    if (!parent_p) {
        bstp->bt_root_p = node_p;
        bstp->bt_min_p  = node_p;
        bstp->bt_max_p  = node_p;

        return node_p;
    }
    const void *parent_data = jw_bstidx_get_data_from_link(parent_p);

    int cmp_res = bstp->bt_compare(node_p + 1, parent_data);
    if (cmp_res < 0) {
        parent_p->bl_left_p = node_p;
        if (bstp->bt_min_p == parent_p) bstp->bt_min_p = node_p;
    } else {
        parent_p->bl_right_p = node_p;
        if (bstp->bt_max_p == parent_p) bstp->bt_max_p = node_p;
    }
    node_p->bl_parent_p = parent_p;

    return node_p;
}


jw_bstidx_link_t *jw_bstidx_find(
    const jw_bstidx_t  *bstp,
    const void         *data
) {
    if (!bstp) return nullptr;

    jw_bstidx_link_t *node_p = bstp->bt_root_p;
    while (node_p) {
        int cmp_res = bstp->bt_compare(data, node_p + 1);
        if (cmp_res < 0) {
            node_p = node_p->bl_left_p;
        } else if (cmp_res > 0) {
            node_p = node_p->bl_right_p;
        } else {
            return node_p;
        }
    }

    return nullptr;
}


jw_bstidx_link_t *jw_bstidx_nodeln_next(jw_bstidx_link_t *node_lnp) {
    if (!node_lnp) return nullptr;

    jw_bstidx_link_t *curr_lnp = node_lnp;
    if (node_lnp->bl_right_p) {
        curr_lnp = curr_lnp->bl_right_p;
        while (curr_lnp->bl_left_p)
            curr_lnp = curr_lnp->bl_left_p;

        return curr_lnp;
    }

    while (
        curr_lnp->bl_parent_p &&
        curr_lnp == curr_lnp->bl_parent_p->bl_right_p
    ) curr_lnp = curr_lnp->bl_parent_p;
    curr_lnp = curr_lnp->bl_parent_p;

    return curr_lnp;
}

jw_bstidx_link_t *jw_bstidx_node_prev(jw_bstidx_link_t *node_lnp) {
    if (!node_lnp) return nullptr;

    jw_bstidx_link_t *curr_lnp = node_lnp;
    if (node_lnp->bl_left_p) {
        curr_lnp = curr_lnp->bl_left_p;
        while (curr_lnp->bl_right_p)
            curr_lnp = curr_lnp->bl_right_p;

        return curr_lnp;
    }

    while (
        curr_lnp->bl_parent_p &&
        curr_lnp == curr_lnp->bl_parent_p->bl_left_p
    ) curr_lnp = curr_lnp->bl_parent_p;
    curr_lnp = curr_lnp->bl_parent_p;

    return curr_lnp;
}

/*
int jw_bstidx_unlink_node(
    jw_bstidx_t       *bstp,
    jw_bstidx_link_t  *node_p
) {
    if (!bstp || !node_p) return -1;
    jw_bstidx_link_t *node_lnp = node_p;

    if (node_lnp == bstp->bt_min_p) {
        bstp->bt_min_p = jw_bstidx_nodeln_next(node_lnp);
    }

    if (node_lnp == bstp->bt_max_p) {
        bstp->bt_max_p = jw_bstidx_node_prev(node_lnp);
    }

    if (node_lnp == bstp->bt_root_p) {
        if (node_lnp->bl_left_p) {
            bstp->bt_root_p = node_lnp->bl_left_p;
            bstp->bt_root_p->bl_parent_p = nullptr;
        } else if (node_lnp->bl_right_p) {
            bstp->bt_root_p = node_lnp->bl_right_p;
            bstp->bt_root_p->bl_parent_p = nullptr;
        } else {
            bstp->bt_root_p = nullptr;
        }
    } else {
        jw_bstidx_link_t *child_lnp = (node_lnp->bl_left_p)
            ? node_lnp->bl_left_p : node_lnp->bl_right_p;

        if (node_lnp->bl_parent_p->bl_left_p == node_lnp) {
            node_lnp->bl_parent_p->bl_left_p = child_lnp;
        } else if (node_lnp->bl_parent_p->bl_right_p == node_lnp) {
            node_lnp->bl_parent_p->bl_right_p = child_lnp;
        }

        if (child_lnp) {
            child_lnp->bl_parent_p = node_lnp->bl_parent_p;
        }
    }

    node_lnp->bl_parent_p   = nullptr;
    node_lnp->bl_left_p     = nullptr;
    node_lnp->bl_right_p    = nullptr;

    return 0;
}
*/

jw_bstidx_link_t *jw_bstidx_first_nodeln(const jw_bstidx_t *bstp) {
    return (!bstp) ? nullptr : bstp->bt_min_p;
}
jw_bstidx_link_t *jw_bstidx_last_nodeln(const jw_bstidx_t *bstp) {
    return (!bstp) ? nullptr : bstp->bt_max_p;
}

jw_bstidx_link_t *jw_bstidx_lower_bound(const jw_bstidx_t *bstp, const void *data) {
    if (!bstp) return nullptr;
    jw_bstidx_link_t *target_np = nullptr;
    auto parent_np = _jw_bstidx_find_insert_parent(bstp, data, &target_np);
    if (target_np) return target_np;
    if (!parent_np) return nullptr;

    int res = bstp->bt_compare(data, jw_bstidx_get_data_from_link(parent_np));
    return (res < 0) ? parent_np : jw_bstidx_nodeln_next(parent_np);
}

jw_bstidx_link_t *jw_bstidx_upper_bound(const jw_bstidx_t *bstp, const void *data) {
    if (!bstp) return nullptr;
    jw_bstidx_link_t *target_np = nullptr;
    auto parent_np = _jw_bstidx_find_insert_parent(bstp, data, &target_np);
    if (target_np) return jw_bstidx_nodeln_next(target_np);
    if (!parent_np) return nullptr;

    int res = bstp->bt_compare(data, jw_bstidx_get_data_from_link(parent_np));
    return (res < 0) ? parent_np : jw_bstidx_nodeln_next(parent_np);
}


#include <jw/fixed_vector.h>
typedef jw_bstidx_link_t *jw_bstidx_nlnptr_t;
JW_DECL_FIXED_VECTOR_TYPE(jw_bstidx_nlnptr_t, jw_fixed_vector_type(jw_bstidx_nlnptr_t));

static void _jw_bstidx_build_from_sorted_lnparr_recursive(
    jw_bstidx_link_t  **arr_begin_lnpp,
    jw_bstidx_link_t  **arr_end_lnpp,
    jw_bstidx_link_t   *parent_lnp,
    jw_bstidx_link_t  **out_root_lnpp
) {
    if (arr_begin_lnpp >= arr_end_lnpp) {
        if (out_root_lnpp) *out_root_lnpp = nullptr;
        return;
    }

//  jw_logger_logfmt(JWLOG_INFO "gap: %td", arr_end_lnpp - arr_begin_lnpp);

    jw_bstidx_link_t **arr_pivot_lnpp = 
        arr_begin_lnpp + (arr_end_lnpp - arr_begin_lnpp) / 2;

    jw_bstidx_link_t *root_lnp = *arr_pivot_lnpp;

    root_lnp->bl_parent_p = parent_lnp;
    _jw_bstidx_build_from_sorted_lnparr_recursive(
        arr_begin_lnpp,
        arr_pivot_lnpp,
        root_lnp,
        &root_lnp->bl_left_p
    );
    _jw_bstidx_build_from_sorted_lnparr_recursive(
        arr_pivot_lnpp + 1,
        arr_end_lnpp,
        root_lnp,
        &root_lnp->bl_right_p
    );

    if (out_root_lnpp) *out_root_lnpp = root_lnp;
}

int jw_bstidx_rebuild(
    jw_bstidx_t        *bstp,
    jw_bstidx_link_t  **nlnp_arr_pp,
    jw_size_t           nlnp_arr_len
) {
    if (!bstp || !nlnp_arr_pp) return -1;
    jw_fixed_vector_type(jw_bstidx_nlnptr_t) nlnpv;
    jw_fixed_vector_init(nlnpv, nlnp_arr_pp, nlnp_arr_len);


    jw_bstidx_link_t *lnp = bstp->bt_min_p;
    while (lnp) {
        if (
            jw_fixed_vector_push_back(jw_bstidx_link_t*, nlnpv, lnp) != 0
        ) goto failed;
        lnp = jw_bstidx_nodeln_next(lnp);
    }

    for (
    __auto_type
        it = jw_fixed_vector_begin(nlnpv);
        it != jw_fixed_vector_end(nlnpv);
        ++it
    ) {
        (*it)->bl_parent_p    = nullptr;
        (*it)->bl_left_p      = nullptr;
        (*it)->bl_right_p     = nullptr;
    }

    _jw_bstidx_build_from_sorted_lnparr_recursive(
        jw_fixed_vector_begin(nlnpv),
        jw_fixed_vector_end(nlnpv),
        nullptr,
        &bstp->bt_root_p
    );
    bstp->bt_min_p = jw_fixed_vector_front(nlnpv);
    bstp->bt_max_p = jw_fixed_vector_back(nlnpv);

    jw_fixed_vector_cleanup(nlnpv);
    return 0;

failed:
    jw_fixed_vector_cleanup(nlnpv);
    return -1;
}

