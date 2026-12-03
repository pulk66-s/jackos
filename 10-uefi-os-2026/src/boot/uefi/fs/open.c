#include "logger.h"
#include "uefi_fs.h"
#include "uefi_logger.h"

int uefi_fs_open_file(
    struct uefi_fs *fs,
    const CHAR16 *path,
    struct uefi_file *file
) {
    EFI_STATUS status;
    struct logger logger;

    uefi_logger_get(&logger);
    logger.info(L"Opening file: %s", path);
    status = uefi_call_wrapper(
        fs->root->Open,
        5, // Number of args
        fs->root,
        &file->protocol,
        (CHAR16 *)path,
        EFI_FILE_MODE_READ,
        0
    );
    if (EFI_ERROR(status)) {
        logger.error(L"Failed to open file: %s, error: %r", path, status);
        return EXIT_FAILURE;
    }
    file->path = (char *)path;
    file->content = NULL;
    return EXIT_SUCCESS;
}

int uefi_fs_close_file(
    __attribute__((unused)) struct uefi_fs *fs,
    struct uefi_file *file
) {
    EFI_STATUS status;
    struct logger logger;

    uefi_logger_get(&logger);
    logger.info(L"Closing file: %s", file->path);
    status = uefi_call_wrapper(
        file->protocol->Close,
        1, // Number of args
        file->protocol
    );
    if (EFI_ERROR(status)) {
        logger.error(L"Failed to close file: %s, error: %r", file->path, status);
        return EXIT_FAILURE;
    }
    if (file->content) {
        FreePool(file->content);
        file->content = NULL;
    }
    return EXIT_SUCCESS;
}
