#include <jwtree/bst.h>
#include <jw/panic.h>
#include <string.h>

int jwtree_bst_init(
    jwtree_bst_t       *bstp,
    jwtree_compare_fn   cmp
) {
    if (!bstp || !cmp) return -1;
    bstp->bt_root_p     = NULL;
    bstp->bt_min_p      = NULL;
    bstp->bt_max_p      = NULL;
    bstp->bt_compare    = cmp;

    return 0;
}

void jwtree_bst_cleanup(jwtree_bst_t *bstp) {
    if (!bstp) return;
    memset(bstp, 0, sizeof(*bstp));
}

static jwtree_bst_link_t *
_jwtree_bst_find_insert_parent(
    jwtree_bst_t       *bstp,
    const void         *data,
    jwtree_bst_node_t **out_target_pp
) {
    if (!bstp) return NULL;
    if (out_target_pp) *out_target_pp = NULL;
    jwtree_bst_link_t *curr_p = bstp->bt_root_p;
    jwtree_bst_link_t *parent_p = NULL;

    while (curr_p) {
        parent_p = curr_p;
        const void *curr_data =
            jw_container_of(curr_p, jwtree_bst_node_t, bn_link)->bn_data;

        int cmp_res = bstp->bt_compare(data, curr_data);
        if (cmp_res < 0) {
            curr_p = curr_p->bl_left_p;
        } else if (cmp_res > 0) {
            curr_p = curr_p->bl_right_p;
        } else {
            if (out_target_pp)
                *out_target_pp = jw_container_of(parent_p, jwtree_bst_node_t, bn_link);

            break;
        }
    }
    return parent_p;
}

jwtree_bst_node_t *jwtree_bst_link_node(
    jwtree_bst_t       *bstp,
    const void         *data,
    jwtree_bst_node_t  *node_p
) {
    if (!bstp || !node_p) return NULL;
    jwtree_bst_link_t *parent_p = NULL;
    jwtree_bst_node_t *target_p = NULL;
    parent_p = _jwtree_bst_find_insert_parent(bstp, data, &target_p);
    if (target_p) return target_p;

    node_p->bn_data = data;
    jwtree_bst_link_t *nodeln_p = &node_p->bn_link;
    nodeln_p->bl_parent_p   = NULL;
    nodeln_p->bl_left_p     = NULL;
    nodeln_p->bl_right_p    = NULL;

    if (!parent_p) {
        bstp->bt_root_p = &node_p->bn_link;
        bstp->bt_min_p  = &node_p->bn_link;
        bstp->bt_max_p  = &node_p->bn_link;

        return node_p;
    }
    const void *parent_data =
        jw_container_of(parent_p, jwtree_bst_node_t, bn_link)->bn_data;

    int cmp_res = bstp->bt_compare(data, parent_data);
    if (cmp_res < 0) {
        parent_p->bl_left_p = &node_p->bn_link;
        if (bstp->bt_min_p == parent_p) bstp->bt_min_p = &node_p->bn_link;
    } else {
        parent_p->bl_right_p = &node_p->bn_link;
        if (bstp->bt_max_p == parent_p) bstp->bt_max_p = &node_p->bn_link;
    }
    nodeln_p->bl_parent_p = parent_p;

    return node_p;
}


jwtree_bst_node_t *jwtree_bst_find(
    const jwtree_bst_t *bstp,
    const void         *data
) {
    if (!bstp) return NULL;

    jwtree_bst_link_t *nodeln_p = bstp->bt_root_p;
    while (nodeln_p) {
        jwtree_bst_node_t *node_p = JWTREE_BST_LINK_TO_NODE(nodeln_p);
        int cmp_res = bstp->bt_compare(data, node_p->bn_data);
        if (cmp_res < 0) {
            nodeln_p = nodeln_p->bl_left_p;
        } else if (cmp_res > 0) {
            nodeln_p = nodeln_p->bl_right_p;
        } else {
            return node_p;
        }
    }

    return NULL;
}


jwtree_bst_link_t *jwtree_bst_nodeln_next(jwtree_bst_link_t *node_lnp) {
    if (!node_lnp) return NULL;

    jwtree_bst_link_t *curr_lnp = node_lnp;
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

jwtree_bst_link_t *jwtree_bst_nodeln_prev(jwtree_bst_link_t *node_lnp) {
    if (!node_lnp) return NULL;

    jwtree_bst_link_t *curr_lnp = node_lnp;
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

int jwtree_bst_unlink_node(
    jwtree_bst_t       *bstp,
    jwtree_bst_node_t  *node_p
) {
    if (!bstp || !node_p) return -1;
    jwtree_bst_link_t *node_lnp = &node_p->bn_link;

    if (node_lnp == bstp->bt_min_p) {
        bstp->bt_min_p = jwtree_bst_nodeln_next(node_lnp);
    }

    if (node_lnp == bstp->bt_max_p) {
        bstp->bt_min_p = jwtree_bst_nodeln_prev(node_lnp);
    }

    if (node_lnp == bstp->bt_root_p) {
        if (node_lnp->bl_left_p) {
            bstp->bt_root_p = node_lnp->bl_left_p;
            bstp->bt_root_p->bl_parent_p = NULL;
        } else if (node_lnp->bl_right_p) {
            bstp->bt_root_p = node_lnp->bl_right_p;
            bstp->bt_root_p->bl_parent_p = NULL;
        } else {
            bstp->bt_root_p = NULL;
        }
    } else {
        jwtree_bst_link_t *child_lnp = (node_lnp->bl_left_p)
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

    node_lnp->bl_parent_p   = NULL;
    node_lnp->bl_left_p     = NULL;
    node_lnp->bl_right_p    = NULL;

    return 0;
}

jwtree_bst_link_t *jwtree_bst_first_nodeln(jwtree_bst_t *bstp) {
    return (!bstp) ? NULL : bstp->bt_min_p;
}
jwtree_bst_link_t *jwtree_bst_last_nodeln(jwtree_bst_t *bstp) {
    return (!bstp) ? NULL : bstp->bt_max_p;
}

jwtree_bst_node_t *jwtree_bst_lower_bound(
    jwtree_bst_t   *bstp,
    void           *data
) {
    if (!bstp) return NULL;
    jwtree_bst_node_t *node_p = NULL;
    _jwtree_bst_find_insert_parent(bstp, data, &node_p);
    return node_p;
}

jwtree_bst_node_t *jwtree_bst_upper_bound(
    jwtree_bst_t   *bstp,
    void           *data
) {
    if (!bstp) return NULL;
    jwtree_bst_node_t *node_p = NULL;
    jwtree_bst_link_t *ln_p = _jwtree_bst_find_insert_parent(bstp, data, &node_p);
    if (!ln_p) return NULL;
    int cmp_res = bstp->bt_compare(node_p->bn_data, data);
    return (cmp_res > 0) ? node_p :
        JWTREE_BST_LINK_TO_NODE(jwtree_bst_nodeln_next(ln_p));
}



#include <jw/fixed_vector.h>
typedef jwtree_bst_link_t *jwtree_bst_nlnptr_t;
JW_DECL_FIXED_VECTOR_TYPE(jwtree_bst_nlnptr_t, jw_fixed_vector_type(jwtree_bst_nlnptr_t));

static void _jwtree_bst_build_from_sorted_lnparr_recursive(
    jwtree_bst_link_t **arr_begin_lnpp,
    jwtree_bst_link_t **arr_end_lnpp,
    jwtree_bst_link_t  *parent_lnp,
    jwtree_bst_link_t **out_root_lnpp
) {
    if (arr_begin_lnpp >= arr_end_lnpp) {
        if (out_root_lnpp) *out_root_lnpp = NULL;
        return;
    }

//  jw_logger_logfmt(JWLOG_INFO "gap: %td", arr_end_lnpp - arr_begin_lnpp);

    jwtree_bst_link_t **arr_pivot_lnpp = 
        arr_begin_lnpp + (arr_end_lnpp - arr_begin_lnpp) / 2;

    jwtree_bst_link_t *root_lnp = *arr_pivot_lnpp;

    root_lnp->bl_parent_p = parent_lnp;
    _jwtree_bst_build_from_sorted_lnparr_recursive(
        arr_begin_lnpp,
        arr_pivot_lnpp,
        root_lnp,
        &root_lnp->bl_left_p
    );
    _jwtree_bst_build_from_sorted_lnparr_recursive(
        arr_pivot_lnpp + 1,
        arr_end_lnpp,
        root_lnp,
        &root_lnp->bl_right_p
    );

    if (out_root_lnpp) *out_root_lnpp = root_lnp;
}

int jwtree_bst_rebuild(
    jwtree_bst_t       *bstp,
    jwtree_bst_link_t **nlnp_arr_pp,
    jw_size_t           nlnp_arr_len
) {
    if (!bstp || !nlnp_arr_pp) return -1;
    jw_fixed_vector_type(jwtree_bst_nlnptr_t) nlnpv;
    jw_fixed_vector_init(nlnpv, nlnp_arr_pp, nlnp_arr_len);


    jwtree_bst_link_t *lnp = bstp->bt_min_p;
    while (lnp) {
        if (
            jw_fixed_vector_push_back(jwtree_bst_link_t*, nlnpv, lnp) != 0
        ) goto failed;
        lnp = jwtree_bst_nodeln_next(lnp);
    }

    for (
    __auto_type
        it = jw_fixed_vector_begin(nlnpv);
        it != jw_fixed_vector_end(nlnpv);
        ++it
    ) {
        (*it)->bl_parent_p    = NULL;
        (*it)->bl_left_p      = NULL;
        (*it)->bl_right_p     = NULL;
    }

    _jwtree_bst_build_from_sorted_lnparr_recursive(
        jw_fixed_vector_begin(nlnpv),
        jw_fixed_vector_end(nlnpv),
        NULL,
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

