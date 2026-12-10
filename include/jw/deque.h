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

#define JW_DECL_DEQUE_TYPE(T) \
typedef _jw_unnamed_deque_type(T) __jw_deque_type_##T

#define jw_deque_type(T) __jw_deque_type_##T

#define jw_deque_init(dq_r, arr_r, arrlen) \
do {\
    (dq_r).dq_data      = (arr_r);  \
    (dq_r).dq_head_idx  = 0;        \
    (dq_r).dq_tail_idx  = 0;        \
    (dq_r).dq_count     = 0u;       \
    (dq_r).dq_capacity  = (arrlen); \
} while(0)

#define jw_deque_cleanup(dq_r) (void)(dq_r)

#define jw_deque_reset(dq_r) \
do {\
    (dq_r).dq_data      = (arr_r);  \
    (dq_r).dq_head_idx  = 0;        \
    (dq_r).dq_tail_idx  = 0;        \
    (dq_r).dq_count     = 0u;       \
    (dq_r).dq_capacity  = (arrlen); \
} while(0)

#define jw_deque_is_full(dq_r) ((dq_r).dq_count == (dq_r).dq_capacity)
#define jw_deque_is_empty(dq_r) (!(dq_r).dq_count)
#define jw_deque_data(dq_r) (dq_r).dq_data
#define jw_deque_count(dq_r) (dq_r).dq_count
#define jw_deque_capacity(dq_r) (dq_r).dq_capacity

#define jw_deque_head_phys_idx(dq_r) (dq_r).dq_head_idx
#define jw_deque_tail_phys_idx(dq_r) (dq_r).dq_tail_idx
#define jw_deque_next_phys_idx(dq_r, idx) ((idx) + 1) % (dq_r).dq_capacity
#define jw_deque_prev_phys_idx(dq_r, idx) ((dq_r).dq_capacity + (idx) - 1) % (dq_r).dq_capacity

#define jw_deque_get_phys_idx(dq_r, idx) (jw_deque_head_phys_idx(dq_r) + (idx)) % (dq_r).dq_capacity
#define jw_deque_get(dq_r, idx) (jw_deque_data(dq_r)[jw_deque_get_phys_idx(dq_r, idx)])


#define jw_deque_push_back(dq_r, elem_r) \
({\
    int __retval = -1;\
    do {\
        if (jw_deque_is_full(dq_r)) break;\
        (dq_r).dq_data[(dq_r).dq_tail_idx] = (elem_r);\
        (dq_r).dq_tail_idx = jw_deque_next_phys_idx(dq_r, (dq_r).dq_tail_idx);\
        ++(dq_r).dq_count;\
        __retval = 0;\
    } while(0);\
    __retval;\
})

#define jw_deque_pop_front(dq_r, out_val_p) \
({\
    int __retval = -1;\
    do {\
        if (jw_deque_is_empty(dq_r)) break;\
        __typeof__((dq_r).dq_data) __out_val_p = (out_val_p);\
        if (out_val_p) *__out_val_p = (dq_r).dq_data[(dq_r).dq_head_idx];\
        (dq_r).dq_head_idx = jw_deque_next_phys_idx(dq_r, (dq_r).dq_head_idx);\
        --(dq_r).dq_count;\
        __retval = 0;\
    } while(0);\
    __retval;\
})

#define jw_deque_push_front(dq_r, elem_r) \
({\
    int __retval = -1;\
    do {\
        if (jw_deque_is_full(dq_r)) break;\
        (dq_r).dq_head_idx = jw_deque_prev_phys_idx(dq_r, (dq_r).dq_head_idx);\
        \
        (dq_r).dq_data[(dq_r).dq_head_idx] = (elem_r);\
        ++(dq_r).dq_count;\
        __retval = 0;\
    } while(0);\
    __retval;\
})

#define jw_deque_pop_back(dq_r, out_val_p) \
({\
    int __retval = -1;\
    do {\
        if (jw_deque_is_empty(dq_r)) break;\
        (dq_r).dq_tail_idx = jw_deque_prev_phys_idx(dq_r, (dq_r).dq_tail_idx);\
        __typeof__((dq_r).dq_data) __out_val_p = (out_val_p);\
        if (__out_val_p) *__out_val_p = (dq_r).dq_data[(dq_r).dq_tail_idx];\
        --(dq_r).dq_count;\
        __retval = 0;\
    } while(0);\
    __retval;\
})

