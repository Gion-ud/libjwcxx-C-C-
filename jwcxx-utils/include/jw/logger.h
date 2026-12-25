#pragma once

#include <stdio.h>

#define JWLOG_ERROR "[ERROR] "
#define JWLOG_INFO  "[INFO] "
#define JWLOG_TRACE "[TRACE] "
#define JWLOG_WARN  "[WARN] "
#define JWLOG_FATAL "[FATAL] "
#define JWLOG_DEBUG "[DEBUG] "

#if !defined(NDEBUG) && !defined(JWNOLOG)

#ifndef JW_NO_LOG_LOC
#define JwLocFmt "[%s@file '%s' line%d] "
#define JwLocArgs __func__, __FILE__, __LINE__
#else
#define JwLocFmt "%s"
#define JwLocArgs ""
#endif

#define jw_logger_logfmt(fmt, ...) \
    do {\
        fflush(stderr);fprintf(stderr, JwLocFmt fmt "\n", JwLocArgs,## __VA_ARGS__);fflush(stderr);\
    } while(0)

#else
#define jw_log_loc(msg)
#define jw_logger_log(msg)
#define jw_logger_logfmt(...)
#define JwLocFmt
#define JwLocArgs

#endif

#define jw_logfmt jw_logger_logfmt
#define jw_log_err(fmt, ...) jw_logfmt(JWLOG_ERROR fmt,## __VA_ARGS__)
#define jw_log_info(fmt, ...) jw_logfmt(JWLOG_INFO fmt,## __VA_ARGS__)
#define jw_log_trace(fmt, ...) jw_logfmt(JWLOG_TRACE fmt,## __VA_ARGS__)
#define jw_log_warn(fmt, ...) jw_logfmt(JWLOG_WARN fmt,## __VA_ARGS__)
#define jw_log_fatal(fmt, ...) jw_logfmt(JWLOG_FATAL fmt,## __VA_ARGS__)
#define jw_log_dbg(fmt, ...) jw_logfmt(JWLOG_DEBUG fmt,## __VA_ARGS__)

#ifdef JWNOLOG_BEGIN
#ifndef JWNOLOG
#define JWNOLOG 
#endif
#endif

#ifdef JWNOLOG_END
#ifdef JWNOLOG
#undef JWNOLOG
#endif 
#endif
