#include <efi/efi.h>
#include <efi/efilib.h>
#include "uefi_fs.h"
#include "uefi_logger.h"
#include "types.h"
#include "config.h"

EFI_STATUS efi_main(void *image_info, void *image_table)
{
    struct fs fs;
    struct uefi_fs_init fs_init_data = {
        .image_handle = (EFI_HANDLE)image_info,
        .system_table = (EFI_SYSTEM_TABLE *)image_table,
    };
    struct logger logger;
    struct file file;

    InitializeLib(image_info, image_table);
    uefi_logger_get(&logger);
    uefi_get_fs((struct uefi_fs *)&fs);
    if (fs.init(&fs, (void *)&fs_init_data) != EXIT_SUCCESS) {
        return EFI_LOAD_ERROR;
    }
    if (fs.list(&fs) == EXIT_SUCCESS) {
        logger.info(L"Listed root directory successfully.");
    } else {
        logger.error(L"Failed to list root directory.");
    }
    if (fs.open(&fs, KERNEL_PATH, &file) == EXIT_SUCCESS) {
        logger.info(L"Opened kernel file successfully.");
    } else {
        logger.error(L"Failed to open kernel file.");
    }
    if (fs.read(&fs, &file, 0) == EXIT_SUCCESS) {
        logger.info(L"Read kernel file successfully.");
    } else {
        logger.error(L"Failed to read kernel file.");
    }
    if (fs.close(&fs, &file) == EXIT_SUCCESS) {
        logger.info(L"Closed kernel file successfully.");
    } else {
        logger.error(L"Failed to close kernel file.");
    }
    while (1);
    return EFI_SUCCESS;
}
