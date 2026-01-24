#include "uefi_fs.h"

int uefi_fs_size_of_file(
    __attribute__((unused)) struct uefi_fs *fs,
    struct uefi_file *file,
    size_t *size
) {
    EFI_STATUS status;
    EFI_FILE_INFO *file_info;
    UINTN info_size = sizeof(EFI_FILE_INFO) + 200;

    file_info = AllocateZeroPool(info_size);
    if (file_info == NULL) {
        return EXIT_FAILURE;
    }
    status = uefi_call_wrapper(
        file->protocol->GetInfo,
        4, // Number of args
        file->protocol,
        &gEfiFileInfoGuid,
        &info_size,
        file_info
    );
    if (status == EFI_BUFFER_TOO_SMALL) {
        FreePool(file_info);
        file_info = AllocatePool(info_size);
        if (!file_info) {
            return EXIT_FAILURE;
        }
        status = uefi_call_wrapper(
            file->protocol->GetInfo,
            4,
            file->protocol,
            &gEfiFileInfoGuid,
            &info_size,
            file_info
        );
    }
    if (EFI_ERROR(status)) {
        return EXIT_FAILURE;
    }
    *size = (size_t)file_info->FileSize;
    FreePool(file_info);
    return EXIT_SUCCESS;
}
