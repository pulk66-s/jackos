#include <efi/efi.h>
#include <efi/efilib.h>
#include "uefi_fs.h"
#include "uefi_logger.h"
#include "types.h"

EFI_STATUS efi_main(void *image_info, void *image_table)
{
    struct fs fs;
    struct uefi_fs_init fs_init_data = {
        .image_handle = (EFI_HANDLE)image_info,
        .system_table = (EFI_SYSTEM_TABLE *)image_table,
    };
    struct logger logger;

    uefi_logger_get(&logger);
    InitializeLib(image_info, image_table);
    uefi_get_fs(&fs);
    if (fs.init(&fs, &fs_init_data) != EXIT_SUCCESS) {
        return EFI_LOAD_ERROR;
    }
    if (fs.list(&fs) == EXIT_SUCCESS) {
        logger.info(L"Listed root directory successfully.");
    } else {
        logger.error(L"Failed to list root directory.");
    }
    return EFI_SUCCESS;
}
