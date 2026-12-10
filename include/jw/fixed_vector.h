#pragma once

#include <jw/types.h>
#include <jw/panic.h>


#define _JW_FIXED_VECTOR_STRUCT(T) \
    struct {                    \
        T          *v_arrp;     \
        size_t      v_len;      \
        size_t      v_maxlen;   \
    }

#define _jw_unnamed_fixed_vector_type(T) _JW_FIXED_VECTOR_STRUCT(T)
#define jw_fixed_vector_type(T) __jw_fixed_vector_type_##T


#define JW_DECL_FIXED_VECTOR_TYPE(T, VecTypeName) \
    typedef _jw_unnamed_fixed_vector_type(T) VecTypeName 

#define jw_make_fixed_vector(arrp, arrlen) \
    {\
        .v_arrp     = (arrp),   \
        .v_len      = 0UL,      \
        .v_maxlen   = (arrlen)  \
    }

#define jw_fixed_vector_init(vec_r, arrp, arrlen) \
    do {\
        (vec_r).v_arrp      = arrp;\
        (vec_r).v_len       = 0UL;\
        (vec_r).v_maxlen    = arrlen;\
    } while(0)


#define jw_fixed_vector_clear(vec_r) \
    do {\
        (vec_r).v_len = 0UL;\
    } while(0)

#define jw_fixed_vector_push_back(T, vec_r, ...) ({\
    int __ret = -1;\
    do {\
        if ((vec_r).v_len == (vec_r).v_maxlen) break;\
        (vec_r).v_arrp[(vec_r).v_len] = (T)__VA_ARGS__;\
        ++(vec_r).v_len;\
        __ret = 0;\
    } while(0);\
    __ret;\
})

#define jw_fixed_vector_pop_back(vec_r) \
    do {\
        if (!(vec_r).v_len) break;\
        --(vec_r).v_len;\
    } while(0)


#define jw_fixed_vector_get(vec_r, i) (vec_r).v_arrp[i]
#define jw_fixed_vector_get_chked(vec_r, i) \
({\
    JW_PANIC_IF(i >= vec_r.v_len);\
    (vec_r).v_arrp[i];\
})
    
#define jw_fixed_vector_cleanup(vec) \
    do {\
        (vec).v_arrp    = NULL;\
        (vec).v_len     = 0UL;\
        (vec).v_maxlen  = 0UL;\
        break;\
    } while(0)

#define jw_fixed_vector_length(vec_r) (vec_r).v_len
#define jw_fixed_vector_capacity(vec_r) (vec_r).v_maxlen
#define jw_fixed_vector_data(vec_r) (vec_r).v_arrp

#define jw_fixed_vector_begin(vec_r) (vec_r).v_arrp
#define jw_fixed_vector_end(vec_r) ((vec_r).v_arrp + (vec_r).v_len)
#define jw_fixed_vector_front(vec_r) (*(vec_r).v_arrp)
#define jw_fixed_vector_back(vec_r) (*((vec_r).v_arrp + (vec_r).v_len - 1))




