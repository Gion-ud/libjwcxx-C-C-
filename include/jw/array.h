#pragma once
#include <jw/types.h>
#include <assert.h>

#ifdef __cplusplus
#define __auto_type auto
#endif


#define JwCArrayIter(c_arr)  __typeof__(*c_arr)*
#define jw_c_array_length(c_arr)  (sizeof(c_arr) / sizeof(*(c_arr)))
#define jw_c_array_begin(c_arr) (c_arr)
#define jw_c_array_end(c_arr) ((c_arr) + jw_c_array_length(c_arr))

#define _JW_UNNAMED_ARRAY_VIEW_TYPE(T) \
    struct {                    \
        const T    *av_data;    \
        jw_size_t   av_length;  \
    }

struct __jw_array_header {
    jw_size_t   ah_length;
//  Type        ah_payload[];
};

struct __jw_dynarr_header {
    jw_size_t   ah_count;
    jw_size_t   ah_capacity;
//  Type        ah_payload[];
};

#define jw_array_view_type(T) __jw_array_view_type_##T

#define JW_MAKE_C_ARRAY_VIEW(c_arr) \
{\
    .av_data    = (c_arr),\
    .av_length  = jw_c_array_length(c_arr),\
}


#include <stdlib.h>
#include <string.h>
#define jw_alloc_array(T, count) \
({\
    T *__arrp = NULL;                           \
    do {                                        \
        __auto_type __ahdrp =                   \
            (__jw_array_header*)malloc(sizeof(__jw_array_header) + (count) * sizeof(T));\
        \
        if (!__ahdrp) break;                    \
        __ahdrp->ah_length = (count);           \
        __arrp = (T*)(__ahdrp + 1);             \
        memset(__arrp, 0, (count) * sizeof(T)); \
    } while (0);                                \
    __arrp;                                     \
})

#define jw_array_get_header(arrp) ((__jw_array_header*)(arrp) - 1)
#define jw_array_length(arrp) (*jw_array_get_header(arrp))
#define jw_array_copy(dest_arr, src_arr, count)                 \
    do {                                                        \
        __typeof__(*(dest_arr)) *__tmp_p = (src_arr);           \
        (void)__tmp_p;                                          \
        memcpy(dest_arr, src_arr, (count) * sizeof(*(src_arr)));\
    } while(0)

#define jw_dealloc_array(ptr, count)    \
    do {                                \
        if (!(ptr)) break;              \
        (void)(count);                  \
        free(jw_array_get_header(ptr)); \
    } while(0)

#define jw_array_new(T, count) jw_alloc_array(T, count)
#define jw_array_free(ptr, count) jw_dealloc_array(ptr, count)







