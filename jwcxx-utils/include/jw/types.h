#pragma once

#include <stddef.h>
#include <stdint.h>

typedef ptrdiff_t   jw_ptrdiff_t;
typedef size_t      jw_size_t;
typedef ptrdiff_t   jw_ssize_t;
typedef ptrdiff_t   jw_offset_t;
typedef ptrdiff_t   jw_soffset_t;
typedef size_t      jw_uoffset_t;
typedef uintptr_t   jw_addr_t;
typedef intptr_t    jw_saddr_t;

typedef jw_offset_t     jw_off_t;
typedef jw_soffset_t    jw_soff_t;
typedef jw_uoffset_t    jw_uoff_t;

typedef int8_t  jw_i8;
typedef int16_t jw_i16;
typedef int32_t jw_i32;
typedef int64_t jw_i64;

typedef int8_t  jw_s8;
typedef int16_t jw_s16;
typedef int32_t jw_s32;
typedef int64_t jw_s64;

typedef uint8_t     jw_u8;
typedef uint16_t    jw_u16;
typedef uint32_t    jw_u32;
typedef uint64_t    jw_u64;

typedef float   jw_f32;
typedef double  jw_f64;

typedef char            jw_char;
typedef signed char     jw_schar;
typedef unsigned char   jw_unchar;
typedef unsigned char   jw_byte;
typedef short           jw_short;
typedef unsigned short  jw_ushort;
typedef int             jw_int;
typedef unsigned int    jw_uint;
typedef long            jw_long;
typedef unsigned long   jw_ulong;
typedef long long       jw_llong;
typedef unsigned long long  jw_ullong;

typedef float   jw_float;
typedef double  jw_double;
typedef long double jw_long_double;


#ifndef _JW_PREFIX_TYPES
typedef jw_i8   i8;
typedef jw_i16  i16;
typedef jw_i32  i32;
typedef jw_i64  i64;

typedef jw_s8   s8;
typedef jw_s16  s16;
typedef jw_s32  s32;
typedef jw_s64  s64;

typedef jw_u8   u8;
typedef jw_u16  u16;
typedef jw_u32  u32;
typedef jw_u64  u64;

typedef jw_f32  f32;
typedef jw_f64  f64;

typedef jw_schar    schar;
typedef jw_unchar   unchar;
typedef jw_byte     byte;
typedef jw_ushort   ushort;
typedef jw_uint     uint;
typedef jw_ulong    ulong;
typedef jw_llong    llong;
typedef jw_ullong   ullong;
#endif

typedef struct _jw_bufhdr_t {
    jw_size_t  b_length;
    jw_byte    b_data[];
} jw_bufhdr_t;

typedef struct _jw_strhdr_t {
    jw_size_t  s_length;
    jw_byte    s_data[];
} jw_strhdr_t;

typedef struct _jw_bufview_t {
    const jw_byte  *bv_data;
    jw_size_t       bv_length;
} jw_bufview_t;

typedef struct _jw_strview_t {
    const jw_char  *sv_data;
    jw_size_t       sv_length;
} jw_strview_t;

typedef struct _jw_memblock_t {
    void       *mb_addr;
    jw_size_t   mb_size;
} jw_memblock_t;

typedef struct _jw_bufobj_t {
    jw_byte    *b_data;
    jw_size_t   b_length;
    jw_size_t   b_capacity;
} jw_bufobj_t, jw_buffer_t;

typedef struct _jw_strobj_t {
    jw_byte    *b_data;
    jw_size_t   b_length;
    jw_size_t   b_capacity;
} jw_strobj_t, jw_string_t;

typedef struct _jw_buf_slice_t {
    jw_byte    *b_data;
    jw_size_t   b_length;
} jw_buf_slice_t;

typedef jw_bufhdr_t jw_buffer_header, jw_byte_string;
typedef jw_strhdr_t jw_string_header;
typedef jw_bufview_t jw_buffer_view;
typedef jw_strview_t jw_string_view;
typedef jw_bufobj_t jw_dynbuf_t, jw_fixedbuf_t,
    jw_dynamic_buffer, jw_fixed_buffer, jw_buffer_object;

typedef struct _jw_list_link_t jw_list_link_t;
struct _jw_list_link_t {
    jw_list_link_t *ll_prev_p;
    jw_list_link_t *ll_next_p;
};

#define JWCleanupType(T, cleanup_func) \
    T __attribute__((cleanup(cleanup_func)))

#if defined(_WIN32)
    #if defined(JW_BUILD_DLL)
        #define JW_EXPORT __attribute__((dllexport))
    #else
        #define JW_EXPORT __attribute__((dllimport))
    #endif
#elif defined(__GNUC__)
    #define JW_EXPORT __attribute__((visibility("default")))
#else
    #define JW_EXPORT
#endif

#ifdef __cplusplus
#define JW_NOEXCEPT noexcept
#else
#define JW_NOEXCEPT
#endif

#ifdef __cplusplus
    #if __cplusplus < 201103L
        #define nullptr NULL
        #define auto __auto_type
    #endif
#else
    #if defined(__STDC_VERSION__) && __STDC_VERSION__ < 202311L
        #define nullptr NULL
        #define auto __auto_type
    #endif
#endif



