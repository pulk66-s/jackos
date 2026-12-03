#ifndef __LOGGER_H__
#define __LOGGER_H__

#include <efi/efi.h>

typedef void (*logger_log_func)(const CHAR16 *fmt, ...);
typedef void (*logger_info_func)(const CHAR16 *fmt, ...);
typedef void (*logger_warn_func)(const CHAR16 *fmt, ...);
typedef void (*logger_error_func)(const CHAR16 *fmt, ...);
typedef void (*logger_debug_func)(const CHAR16 *fmt, ...);

struct logger {
    logger_log_func log;
    logger_info_func info;
    logger_warn_func warn;
    logger_error_func error;
    logger_debug_func debug;
};

#endif
