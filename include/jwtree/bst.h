#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <jw/types.h>

typedef struct _jwtree_bst_link_t jwtree_bst_link_t;
struct _jwtree_bst_link_t {
    jwtree_bst_link_t  *bl_parent_p;
    jwtree_bst_link_t  *bl_left_p;
    jwtree_bst_link_t  *bl_right_p;
};

typedef int (*jwtree_compare_fn)(const void *, const void *);
//typedef void *(*jwtree_link_get_data_fn)(const jwtree_bst_link_t *);


typedef struct _jwtree_bst_t {
    jwtree_bst_link_t  *bt_root_p;
    jwtree_bst_link_t  *bt_min_p;
    jwtree_bst_link_t  *bt_max_p;
    jwtree_compare_fn   bt_compare;
//  jwtree_link_get_data_fn bt_get_data;
} jwtree_bst_t;


JW_EXPORT int jwtree_bst_init(
    jwtree_bst_t       *bstp,
    jwtree_compare_fn   cmp
) JW_NOEXCEPT;

JW_EXPORT void jwtree_bst_cleanup(jwtree_bst_t *bstp) JW_NOEXCEPT;

JW_EXPORT jwtree_bst_link_t *jwtree_bst_link_node(
    jwtree_bst_t       *bstp,
    jwtree_bst_link_t  *node_p
) JW_NOEXCEPT;

JW_EXPORT jwtree_bst_link_t *jwtree_bst_find(
    const jwtree_bst_t *bstp,
    const void         *data
) JW_NOEXCEPT;

JW_EXPORT jwtree_bst_link_t *jwtree_bst_nodeln_next(jwtree_bst_link_t *node_lnp) JW_NOEXCEPT;
JW_EXPORT jwtree_bst_link_t *jwtree_bst_nodeln_prev(jwtree_bst_link_t *node_lnp) JW_NOEXCEPT;
JW_EXPORT jwtree_bst_link_t *jwtree_bst_first_nodeln(const jwtree_bst_t *bstp) JW_NOEXCEPT;
JW_EXPORT jwtree_bst_link_t *jwtree_bst_last_nodeln(const jwtree_bst_t *bstp) JW_NOEXCEPT;
JW_EXPORT jwtree_bst_link_t *
    jwtree_bst_lower_bound(const jwtree_bst_t *bstp, const void *data) JW_NOEXCEPT;

JW_EXPORT jwtree_bst_link_t *
    jwtree_bst_upper_bound(const jwtree_bst_t *bstp, const void *data) JW_NOEXCEPT;

/*
JW_EXPORT int jwtree_bst_unlink_node(
    jwtree_bst_t       *bstp,
    jwtree_bst_link_t  *node_p
) JW_NOEXCEPT;
*/


JW_EXPORT int jwtree_bst_rebuild(
    jwtree_bst_t       *bstp,
    jwtree_bst_link_t **nlnp_arr_pp,
    jw_size_t           nlnp_arr_len
) JW_NOEXCEPT;

#define jwtree_bst_get_data_from_link(lnp) ((lnp) + 1)

#ifdef __cplusplus
}
#endif
