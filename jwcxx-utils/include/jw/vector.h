#pragma once

#include <stddef.h>



#define _jw_unnamed_vector_type(ElemType) \
    struct {                    \
        ElemType   *v_data;     \
        size_t      v_length;   \
        size_t      v_capacity; \
    }

#define jw_vector_type(T) _jw_unnamed_vector_type(T)
#define jw_vector_default_type_name(T) __jw_vector_type_##T

#define JW_VEC_INIT_CAP 4u


#include <stdlib.h>
#include <string.h>

#define jw_vector_is_init(vec) (!!(vec).v_data)

#define jw_vector_init(vec) \
    do {\
        (vec).v_data        = NULL;\
        (vec).v_length      = 0UL;\
        (vec).v_capacity    = 0UL;\
    } while(0)

#define jw_vector_clear(vec) \
    do {\
        (vec).v_length = 0UL;\
    } while(0)

#define jw_vector_reserve(T, vec, new_cap) \
({\
    int __retval = -1;                                      \
    do{                                                     \
        T *__new_arr =                                      \
            (T*)realloc((vec).v_data, new_cap * sizeof(T)); \
        if (!__new_arr) break;                              \
        memset(                                             \
            __new_arr + (vec).v_length,                     \
            0,                                              \
            (new_cap - (vec).v_length) * sizeof(T)          \
        );                                                  \
        (vec).v_data     = __new_arr;                       \
        (vec).v_capacity = new_cap;                         \
        __retval = 0;                                       \
    } while (0);                                            \
    __retval;                                               \
}) 

#define jw_vector_push_back(T, vec, ...) \
({\
    int __retval = -1;\
    do {\
        if ((vec).v_length == (vec).v_capacity) {           \
            size_t new_cap = ((vec).v_capacity)             \
                ? (vec).v_capacity * 2 : JW_VEC_INIT_CAP;   \
            \
            __retval = jw_vector_reserve(T, vec, new_cap);  \
            if (__retval) break;                            \
        }                                                   \
        (vec).v_data[(vec).v_length] = (T)__VA_ARGS__;      \
        ++(vec).v_length;                                   \
        __retval = 0;                                       \
        break;                                              \
    } while(0);\
    __retval;\
})

#define jw_vector_pop_back(vec) \
    do {\
        if (!(vec).v_length) break;\
        --(vec).v_length;\
    } while(0)

#define jw_vector_get(vec, i) (vec).v_data[i]

#define jw_vector_cleanup(vec) \
    do {\
        free((vec).v_data);\
        (vec).v_data        = NULL;\
        (vec).v_length      = 0UL;\
        (vec).v_capacity    = 0UL;\
        break;\
    } while(0)

#define jw_vector_length(vec) (vec).v_length
#define jw_vector_capacity(vec) (vec).v_capacity
#define jw_vector_data(vec) (vec).v_data

#define jw_vector_begin(vec) ((vec).v_data)
#define jw_vector_end(vec) ((vec).v_data + (vec).v_length)
#define jw_vector_front(vec) *((vec).v_data)
#define jw_vector_back(vec) *((vec).v_data + (vec).v_length - 1)




