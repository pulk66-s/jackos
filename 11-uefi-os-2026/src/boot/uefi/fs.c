#include "fs.h"
#include "uefi_fs.h"
#include "types.h"

static int uefi_init_fs(struct uefi_fs *fs, struct uefi_fs_init *data)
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
        (EFI_FILE_PROTOCOL **)&fs->root
    );
    if (EFI_ERROR(status))
        return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

void uefi_get_fs(struct uefi_fs *fs)
{
    fs->root = NULL;
    fs->init = uefi_init_fs;
    fs->list = uefi_fs_list_directory;
    fs->open = uefi_fs_open_file;
    fs->read = uefi_fs_read_file;
    fs->close = uefi_fs_close_file;
    fs->size_of = uefi_fs_size_of_file;
}
