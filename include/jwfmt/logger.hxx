#pragma once

#include <jwfmt/format.hxx>


#include <stdio.h>

#define JWFMT_LOGLEVEL_ERROR "[ERROR] "
#define JWFMT_LOGLEVEL_INFO  "[INFO] "
#define JWFMT_LOGLEVEL_TRACE "[TRACE] "
#define JWFMT_LOGLEVEL_WARN  "[WARN] "
#define JWFMT_LOGLEVEL_FATAL "[FATAL] "
#define JWFMT_LOGLEVEL_DEBUG "[DEBUG] "

#ifndef JWFMT_NO_LOG_LOC
#define JWFMT_LOGLOC_FMT "[{}@file '{}' line{}] "
#define JWFMT_LOGLOC_ARGS __func__, __FILE__, __LINE__
#else
#define JWFMT_LOGLOC_FMT "{}"
#define JWFMT_LOGLOC_ARGS ""
#endif

#if _JWFMT_HAS_LIBJWSTRM
#define jwfmt_logger_println(fmt, ...) \
    do {\
        jwstrm::cout->flush();\
        jwfmt::strm_println(jwstrm::cerr, JWFMT_LOGLOC_FMT fmt, JWFMT_LOGLOC_ARGS,## __VA_ARGS__);\
        jwstrm::cerr->flush();\
    } while (0)
#else
#define jwfmt_logger_println(fmt, ...) \
    do {\
        jwfmt::cfile_println(stderr, JWFMT_LOGLOC_FMT fmt, JWFMT_LOGLOC_ARGS,## __VA_ARGS__);\
    } while (0)
#endif


#define jwfmt_log jwfmt_logger_println
#define jwfmt_log_err(fmt, ...) jwfmt_log(JWFMT_LOGLEVEL_ERROR fmt,## __VA_ARGS__)
#define jwfmt_log_info(fmt, ...) jwfmt_log(JWFMT_LOGLEVEL_INFO fmt,## __VA_ARGS__)
#define jwfmt_log_trace(fmt, ...) jwfmt_log(JWFMT_LOGLEVEL_TRACE fmt,## __VA_ARGS__)
#define jwfmt_log_warn(fmt, ...) jwfmt_log(JWFMT_LOGLEVEL_WARN fmt,## __VA_ARGS__)
#define jwfmt_log_fatal(fmt, ...) jwfmt_log(JWFMT_LOGLEVEL_FATAL fmt,## __VA_ARGS__)
#define jwfmt_log_dbg(fmt, ...) jwfmt_log(JWFMT_LOGLEVEL_DEBUG fmt,## __VA_ARGS__)




