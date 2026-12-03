#include "logger.h"
#include "config.h"
#include <efi/efi.h>
#include <efi/efilib.h>

static void uefi_logger_info(const CHAR16 *fmt, ...)
{
#if LOGGING_INFO == 1
    va_list args;

    va_start(args, fmt);
    Print(L"[INFO] ");
    VPrint(fmt, args);
    Print(L"\n");
    va_end(args);
#endif
}

static void uefi_logger_warn(const CHAR16 *fmt, ...)
{
#if LOGGING_WARN == 1
    va_list args;

    va_start(args, fmt);
    Print(L"[WARN] ");
    VPrint(fmt, args);
    Print(L"\n");
    va_end(args);
#endif
}

static void uefi_logger_error(const CHAR16 *fmt, ...)
{
#if LOGGING_ERROR == 1
    va_list args;

    va_start(args, fmt);
    Print(L"[ERROR] ");
    VPrint(fmt, args);
    Print(L"\n");
    va_end(args);
#endif
}

static void uefi_logger_debug(const CHAR16 *fmt, ...)
{
#if LOGGING_DEBUG == 1
    va_list args;

    va_start(args, fmt);
    Print(L"[DEBUG] ");
    VPrint(fmt, args);
    Print(L"\n");
    va_end(args);
#endif
}

static void uefi_logger_log(const CHAR16 *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    VPrint(fmt, args);
    va_end(args);
}

void uefi_logger_get(struct logger *logger)
{
    logger->info = uefi_logger_info;
    logger->warn = uefi_logger_warn;
    logger->error = uefi_logger_error;
    logger->debug = uefi_logger_debug;
    logger->log = uefi_logger_log;
}
