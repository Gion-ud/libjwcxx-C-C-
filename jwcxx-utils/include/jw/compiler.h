#pragma once


#define JW_CLEANUP_TYPE(T, cleanup_func) \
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

#ifdef __cplusplus
    #define JW_EXTERN_C extern "C"
    #define JW_BEGIN_EXTERN_C JW_EXTERN_C {
    #define JW_END_EXTERN_C }
#else
    #define JW_EXTERN_C
    #define JW_BEGIN_EXTERN_C
    #define JW_END_EXTERN_C
#endif

#ifdef __cplusplus
    #define JW_DISABLE_COPY_AND_ASSIGN(_Ty) \
        _Ty(const _Ty &) = delete;\
        _Ty &operator=(const _Ty &) = delete;

#else
    #define JW_DISABLE_COPY_AND_ASSIGN(_Ty)
#endif

#define JW_INTERFACE struct

#ifdef __cplusplus
    #define JW_PURE = 0
#else
    #define JW_PURE
#endif

#define JW_INLINE inline
#define JW_STATIC static
#define JW_EXTERN extern
#define JW_ALWAYS_INLINE __attribute__((always_inline))
#define JW_MAYBE_UNUSED __attribute__((unused))

