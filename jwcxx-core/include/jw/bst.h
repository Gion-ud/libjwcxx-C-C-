#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <jw/types.h>
#include <jw/compiler.h>


typedef struct _jw_bstidx_link_t jw_bstidx_link_t;
struct _jw_bstidx_link_t {
    jw_bstidx_link_t   *bl_parent_p;
    jw_bstidx_link_t   *bl_left_p;
    jw_bstidx_link_t   *bl_right_p;
};

typedef int (*jwtree_compare_fn)(const void *, const void *);
//typedef void *(*jwtree_link_get_data_fn)(const jw_bstidx_link_t *);


typedef struct _jw_bstidx_t {
    jw_bstidx_link_t   *bt_root_p;
    jw_bstidx_link_t   *bt_min_p;
    jw_bstidx_link_t   *bt_max_p;
    jwtree_compare_fn   bt_compare;
//  jwtree_link_get_data_fn bt_get_data;
} jw_bstidx_t;


JW_EXPORT int jw_bstidx_init(
    jw_bstidx_t        *bstp,
    jwtree_compare_fn   cmp
) JW_NOEXCEPT;

JW_EXPORT void jw_bstidx_cleanup(jw_bstidx_t *bstp) JW_NOEXCEPT;

JW_EXPORT jw_bstidx_link_t *jw_bstidx_link_node(
    jw_bstidx_t        *bstp,
    jw_bstidx_link_t   *node_p
) JW_NOEXCEPT;

JW_EXPORT jw_bstidx_link_t *jw_bstidx_find(
    const jw_bstidx_t  *bstp,
    const void         *data
) JW_NOEXCEPT;

JW_EXPORT jw_bstidx_link_t *jw_bstidx_nodeln_next(jw_bstidx_link_t *node_lnp) JW_NOEXCEPT;
JW_EXPORT jw_bstidx_link_t *jw_bstidx_nodeln_prev(jw_bstidx_link_t *node_lnp) JW_NOEXCEPT;
JW_EXPORT jw_bstidx_link_t *jw_bstidx_first_nodeln(const jw_bstidx_t *bstp) JW_NOEXCEPT;
JW_EXPORT jw_bstidx_link_t *jw_bstidx_last_nodeln(const jw_bstidx_t *bstp) JW_NOEXCEPT;
JW_EXPORT jw_bstidx_link_t *
    jw_bstidx_lower_bound(const jw_bstidx_t *bstp, const void *data) JW_NOEXCEPT;

JW_EXPORT jw_bstidx_link_t *
    jw_bstidx_upper_bound(const jw_bstidx_t *bstp, const void *data) JW_NOEXCEPT;

/*
JW_EXPORT int jw_bstidx_unlink_node(
    jw_bstidx_t       *bstp,
    jw_bstidx_link_t  *node_p
) JW_NOEXCEPT;
*/


JW_EXPORT int jw_bstidx_rebuild(
    jw_bstidx_t        *bstp,
    jw_bstidx_link_t  **nlnp_arr_pp,
    jw_size_t           nlnp_arr_len
) JW_NOEXCEPT;

#define jw_bstidx_get_data_from_link(lnp) ((lnp) + 1)

#ifdef __cplusplus
}
#endif
