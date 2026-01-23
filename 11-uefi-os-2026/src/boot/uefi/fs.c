#include "fs.h"
#include "uefi_fs.h"
#include "types.h"

static int uefi_init_fs(struct fs *fs, struct uefi_fs_init *data)
{
    EFI_STATUS status;
    EFI_LOADED_IMAGE *loaded_image = NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *uefi_fs = NULL;

    status = uefi_call_wrapper(
        gBS->HandleProtocol,
        3, // Number of args
        data->image_handle,
        &LoadedImageProtocol,
        (void **)&loaded_image
    );
    if (EFI_ERROR(status) || !loaded_image)
        return EXIT_FAILURE;
    status = uefi_call_wrapper(
        gBS->HandleProtocol,
        3, // Number of args
        loaded_image->DeviceHandle,
        &FileSystemProtocol,
        (void **)&uefi_fs
    );
    if (EFI_ERROR(status) || !uefi_fs)
        return EXIT_FAILURE;
    status = uefi_call_wrapper(
        uefi_fs->OpenVolume,
        2, // Number of args
        uefi_fs,
        (EFI_FILE_PROTOCOL **)&fs->data
    );
    if (EFI_ERROR(status))
        return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

void uefi_get_fs(struct fs *fs)
{
    fs->data = NULL;
    fs->init = (fs_init)uefi_init_fs;
    fs->list = (fs_list_directory)uefi_fs_list_directory;
}
