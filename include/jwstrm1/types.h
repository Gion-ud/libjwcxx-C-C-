#pragma once
#include <jw/types.h>


//#define JWSTRM_EXPORT __attribute__((visibility("default")))


#if defined(_WIN32)
    #ifdef JWSTRM_BUILD_DLL
        #define JWSTRM_EXPORT __attribute__((dllexport))
    #else
        #define JWSTRM_EXPORT __attribute__((dllimport))
    #endif
#elif defined(__GNUC__)
    #define JWSTRM_EXPORT __attribute__((visibility("default")))
#else
    #define JWSTRM_EXPORT
#endif

#ifdef JWSTRM_PURE_INTERFACE
    #define JWSTRM_EXPORT_CONCRETE
#else
    #define JWSTRM_EXPORT_CONCRETE JWSTRM_EXPORT
#endif


#ifdef __cplusplus
#define JWSTRM_NOEXCEPT noexcept
#else
#define JWSTRM_NOEXCEPT
#endif

enum JWSTRM_STATUS {
    JWSTRM_ERR      = -1,
    JWSTRM_OK       = 0,
//  JWSTRM_EOF      = 1,
    JWSTRM_EINVAL   = 2,
    JWSTRM_ENOMEM   = 3,
    JWSTRM_ENOTSUP  = 4,
    JWSTRM_EIO      = 5,
};

#define JWSTRM_SEEK_SET 0
#define JWSTRM_SEEK_CUR 1
#define JWSTRM_SEEK_END 2

typedef struct _jw_istrmbuf_t {
    const jw_char  *sb_rbase_p;
    const jw_char  *sb_rpos_p;
    const jw_char  *sb_rend_p;
} jw_istrmbuf_t;

typedef struct _jw_ostrmbuf_t {
    jw_char        *sb_wbase_p;
    jw_char        *sb_wpos_p;
    jw_char        *sb_wend_p;
} jw_ostrmbuf_t;


typedef struct _jw_strmbuf_t {
    jw_char        *sb_wbase_p;
    jw_char        *sb_wpos_p;
    jw_char        *sb_wend_p;
    const jw_char  *sb_rbase_p;
    const jw_char  *sb_rpos_p;
    const jw_char  *sb_rend_p;
} jw_strmbuf_t;

typedef struct _jw_strmbuf_view_t {
    const jw_char  *sb_wbufp;
    jw_uoff_t       sb_wpos;
    jw_uoff_t       sb_wlen;
    const jw_char  *sb_rbufp;
    jw_uoff_t       sb_rpos;
    jw_uoff_t       sb_rlen;
} jw_strmbuf_view_t;





