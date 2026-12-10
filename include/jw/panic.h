#pragma once

#include <jw/logger.h>
#include <stdio.h>
#include <stdlib.h>

#define JW_PANIC_IF(cond) \
do {\
    if (!(cond)) break;\
    fprintf(stderr, JWLOG_FATAL\
        "JW_PANIC_IF\n\tcondition: " #cond ";\n\tfile: \"%s\";\n\tfunction: %s;\n\tline: %d;\n",\
        __FILE__, __func__, __LINE__\
    );\
    abort();\
} while(0)


#define JW_PANIC(msg) \
do {\
    fprintf(stderr, JWLOG_FATAL\
        "JW_PANIC\n\tmessage: " msg ";\n\tfile: \"%s\";\n\tfunction: %s;\n\tline: %d;\n",\
        __FILE__, __func__, __LINE__\
    );\
    abort();\
} while(0)

#define JW_FATAL(msg) JW_PANIC(msg)

