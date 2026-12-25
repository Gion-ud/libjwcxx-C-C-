#pragma once

#include <jw/types.h>

#define _JW_UNNAMED_DEQUE_TYPE(T) \
struct {\
    T          *dq_data;\
    jw_int      dq_head_idx;\
    jw_int      dq_tail_idx;\
    jw_uint     dq_count;\
    jw_uint     dq_capacity;\
}

#define _jw_unnamed_deque_type(T) _JW_UNNAMED_DEQUE_TYPE(T)

#define jw_deque_type(T) __jw_deque_type_##T

#define JW_DECL_DEQUE_TYPE(T, DequeTypeName) \
typedef _jw_unnamed_deque_type(T) DequeTypeName

#define jw_deque_is_full(dqp) ((dqp)->dq_count == (dqp)->dq_capacity)
#define jw_deque_is_empty(dqp) (!(dqp)->dq_count)
#define jw_deque_data(dqp) (dqp)->dq_data
#define jw_deque_count(dqp) (dqp)->dq_count
#define jw_deque_capacity(dqp) (dqp)->dq_capacity
#define jw_deque_head_phys_idx(dqp) (dqp)->dq_head_idx
#define jw_deque_tail_phys_idx(dqp) (dqp)->dq_tail_idx
#define jw_deque_next_phys_idx(dqp, idx) ((idx) + 1) % (dqp)->dq_capacity
#define jw_deque_prev_phys_idx(dqp, idx) ((dqp)->dq_capacity + (idx) - 1) % (dqp)->dq_capacity

#define jw_deque_get_phys_idx(dqp, idx) (jw_deque_head_phys_idx(dqp) + (idx)) % (dqp)->dq_capacity
#define jw_deque_get(dqp, idx) (jw_deque_data(dqp)[jw_deque_get_phys_idx(dqp, idx)])

#define _JW_DEQUE_ELEM_TYPE(DequeType) __typeof__(*((DequeType*)0)->dq_data)

#define JW_DEQUE_GENERATE(DequeType, T) \
\
typedef T DequeType##_ElemType; \
static inline int \
DequeType##_jw_deque_init(          \
    DequeType              *dqp,    \
    DequeType##_ElemType   *arrp,   \
    jw_size_t               arrlen  \
) {\
    if (!dqp || !arrp || !arrlen) return -1;\
    dqp->dq_data      = arrp;               \
    dqp->dq_head_idx  = 0;                  \
    dqp->dq_tail_idx  = 0;                  \
    dqp->dq_count     = 0u;                 \
    dqp->dq_capacity  = arrlen;             \
    return 0;                               \
}\
\
static inline void \
DequeType##_jw_deque_cleanup(DequeType *dqp) { (void)dqp; }\
\
static inline void \
DequeType##_jw_deque_reset(DequeType *dqp) {\
    if (!dqp) return;       \
    dqp->dq_head_idx  = 0;  \
    dqp->dq_tail_idx  = 0;  \
    dqp->dq_count     = 0u; \
}\
\
static inline int \
DequeType##_jw_deque_push_back(         \
    DequeType                  *dqp,    \
    const DequeType##_ElemType *elem_p  \
) {\
    if (!dqp || !elem_p || jw_deque_is_full(dqp)) return -1;    \
    dqp->dq_data[dqp->dq_tail_idx] = *elem_p;                   \
    dqp->dq_tail_idx =                                          \
        jw_deque_next_phys_idx(dqp, dqp->dq_tail_idx);          \
    \
    ++dqp->dq_count;                                            \
    return 0;                                                   \
}\
\
static inline int \
DequeType##_jw_deque_pop_front(         \
    DequeType              *dqp,        \
    DequeType##_ElemType   *out_elem_p  \
) {\
    if (!dqp || jw_deque_is_empty(dqp)) return -1;      \
    if (out_elem_p)                                     \
        *out_elem_p = dqp->dq_data[dqp->dq_head_idx];   \
    \
    dqp->dq_head_idx =                                  \
        jw_deque_next_phys_idx(dqp, dqp->dq_head_idx);  \
    \
    --dqp->dq_count;                                    \
    return 0;                                           \
}\
\
static inline int \
DequeType##_jw_deque_push_front(        \
    DequeType                  *dqp,    \
    const DequeType##_ElemType *elem_p  \
) {\
    if (!dqp || !elem_p || jw_deque_is_full(dqp)) return -1;    \
    dqp->dq_head_idx =                                  \
        jw_deque_prev_phys_idx(dqp, dqp->dq_head_idx);  \
    \
    dqp->dq_data[dqp->dq_head_idx] = *elem_p;           \
    ++dqp->dq_count;                                    \
    return 0;                                           \
}\
\
static inline int \
DequeType##_jw_deque_pop_back(          \
    DequeType              *dqp,        \
    DequeType##_ElemType   *out_elem_p  \
) {\
    if (!dqp || jw_deque_is_empty(dqp)) return -1;      \
    dqp->dq_tail_idx =                                  \
        jw_deque_prev_phys_idx(dqp, dqp->dq_tail_idx);  \
    \
    if (out_elem_p) *out_elem_p =                       \
        dqp->dq_data[dqp->dq_tail_idx];                 \
    \
    --dqp->dq_count;                                    \
    return 0;                                           \
}\


#define jw_deque_init(DequeType, dqp, arrp, arrlen) \
    DequeType##_jw_deque_init(dqp, arrp, arrlen)

#define jw_deque_cleanup(DequeType, dqp)  \
    DequeType##_jw_deque_cleanup(dqp)

#define jw_deque_reset(DequeType, dqp) \
    DequeType##_jw_deque_reset(dqp)


#define jw_deque_push_back(DequeType, dqp, elem_p) \
    DequeType##_jw_deque_push_back(dqp, elem_p)

#define jw_deque_pop_front(DequeType, dqp, out_elem_p) \
    DequeType##_jw_deque_pop_front(dqp, out_elem_p)

#define jw_deque_push_front(DequeType, dqp, elem_p) \
    DequeType##_jw_deque_push_front(dqp, elem_p)

#define jw_deque_pop_back(DequeType, dqp, out_elem_p) \
    DequeType##_jw_deque_pop_back(dqp, out_elem_p)


