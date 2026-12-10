#pragma once

#include <jw/types.h>
#include <jw/container_of.h>

typedef struct _jwtree_bst_link_t jwtree_bst_link_t;
struct _jwtree_bst_link_t {
    jwtree_bst_link_t  *bl_parent_p;
    jwtree_bst_link_t  *bl_left_p;
    jwtree_bst_link_t  *bl_right_p;
};

typedef struct _jwtree_bst_node_t {
    jwtree_bst_link_t   bn_link;
    const void         *bn_data;
} jwtree_bst_node_t;

typedef int (*jwtree_compare_fn)(const void *, const void *);
//typedef void *(*jwtree_link_get_data_fn)(const jwtree_bst_link_t *);


typedef struct _jwtree_bst_t {
    jwtree_bst_link_t  *bt_root_p;
    jwtree_bst_link_t  *bt_min_p;
    jwtree_bst_link_t  *bt_max_p;
    jwtree_compare_fn   bt_compare;
//  jwtree_link_get_data_fn bt_get_data;
} jwtree_bst_t;


extern int jwtree_bst_init(
    jwtree_bst_t       *bstp,
    jwtree_compare_fn   cmp
);
extern void jwtree_bst_cleanup(jwtree_bst_t *bstp);
extern jwtree_bst_node_t *jwtree_bst_link_node(
    jwtree_bst_t       *bstp,
    const void         *data,
    jwtree_bst_node_t  *node_p
);
extern jwtree_bst_node_t *jwtree_bst_find(
    const jwtree_bst_t *bstp,
    const void         *data
);

extern jwtree_bst_link_t *jwtree_bst_nodeln_next(jwtree_bst_link_t *node_lnp);
extern jwtree_bst_link_t *jwtree_bst_nodeln_prev(jwtree_bst_link_t *node_lnp);
extern jwtree_bst_link_t *jwtree_bst_first_nodeln(jwtree_bst_t *bstp);
extern jwtree_bst_link_t *jwtree_bst_last_nodeln(jwtree_bst_t *bstp);
extern jwtree_bst_node_t *
    jwtree_bst_lower_bound(jwtree_bst_t *bstp, void *data);

extern jwtree_bst_node_t *
    jwtree_bst_upper_bound(jwtree_bst_t *bstp, void *data);

extern int jwtree_bst_unlink_node(
    jwtree_bst_t       *bstp,
    jwtree_bst_node_t  *node_p
);
extern int jwtree_bst_rebuild(
    jwtree_bst_t       *bstp,
    jwtree_bst_link_t **nlnp_arr_pp,
    jw_size_t           nlnp_arr_len
);

#include <jw/container_of.h>
#define JWTREE_BST_LINK_TO_NODE(node_lnp) \
    jw_container_of(node_lnp, jwtree_bst_node_t, bn_link)


