#pragma once

#include <jw/logger.h>

#ifdef __cplusplus
#include <jwstrm1/fstream.hxx>
#else
#include <jwstrm1/fstream.h>
#endif

#ifdef jw_logger_logfmt
#undef jw_logger_logfmt

#ifdef __cplusplus
#define jw_logger_logfmt(fmt, ...) \
    do {\
        jwstrm::cout->flush(); \
        jwstrm::cerr->printf(JwLocFmt fmt "\n", JwLocArgs,## __VA_ARGS__); \
        jwstrm::cerr->flush(); \
    } while(0)
#else
#define jw_logger_logfmt(fmt, ...) \
    do {\
        jwstrm_flush(jwstrm_stdout); \
        jwstrm_printf(jwstrm_stderr, JwLocFmt fmt "\n", JwLocArgs,## __VA_ARGS__); \
        jwstrm_flush(jwstrm_stderr); \
    } while(0)
#endif

#endif
