#ifndef __UEFI_LOGGER_H__
#define __UEFI_LOGGER_H__

#include "logger.h"
#include <efi/efi.h>
#include <efi/efilib.h>
#include "types.h"

void uefi_logger_get(struct logger *logger);

#endif
