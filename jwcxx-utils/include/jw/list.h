#pragma once

#include <jw/types.h>

typedef jw_list_link_t jw_linked_list_t;

#define jw_list_init(list_lnp) \
do {\
    (list_lnp)->ll_prev_p = (list_lnp);\
    (list_lnp)->ll_next_p = (list_lnp);\
} while(0)

#define JW_LIST_HEAD(list_lnp) (list_lnp)->ll_next_p
#define JW_LIST_TAIL(list_lnp) (list_lnp)->ll_prev_p
#define JW_LIST_END(list_lnp) (list_lnp)
#define JW_LIST_PREV(list_lnp) (list_lnp)->ll_prev_p
#define JW_LIST_NEXT(list_lnp) (list_lnp)->ll_next_p

static inline void jw_list_add_head(
    jw_list_link_t *head_lnp,
    jw_list_link_t *lnp
) {
    if (!head_lnp || !lnp) return;
    lnp->ll_prev_p      = head_lnp;
    lnp->ll_next_p      = head_lnp->ll_next_p;
    lnp->ll_next_p->ll_prev_p = lnp;
    head_lnp->ll_next_p = lnp;
}

static inline void jw_list_add_tail(
    jw_list_link_t *head_lnp,
    jw_list_link_t *lnp
) {
    lnp->ll_next_p      = head_lnp;
    lnp->ll_prev_p      = head_lnp->ll_prev_p;
    lnp->ll_prev_p->ll_next_p = lnp;
    head_lnp->ll_prev_p = lnp;
}

#define jw_list_link_head(head_lnp, lnp) jw_list_add_head(head_lnp, lnp)
#define jw_list_link_tail(head_lnp, lnp) jw_list_add_tail(head_lnp, lnp)

static inline void jw_list_unlink(jw_list_link_t *lnp) {
    if (!lnp) return;
    lnp->ll_prev_p->ll_next_p = lnp->ll_next_p;
    lnp->ll_next_p->ll_prev_p = lnp->ll_prev_p;
    lnp->ll_prev_p = lnp;
    lnp->ll_next_p = lnp;
}






