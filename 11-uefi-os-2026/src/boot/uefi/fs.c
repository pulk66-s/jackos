#include "fs.h"
#include "uefi_fs.h"
#include "types.h"

#define MAX_FILENAME_NB_CHAR    128
#define UNICODE_SIZE            2
#define MAX_FILENAME_SIZE       (MAX_FILENAME_NB_CHAR * UNICODE_SIZE)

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

static int uefi_fs_list_directory(struct fs *fs)
{
    EFI_STATUS status;
    EFI_FILE_PROTOCOL *dir = (EFI_FILE_PROTOCOL *)fs->data;
    EFI_FILE_INFO *info = NULL;
    UINTN buffer_size = sizeof(EFI_FILE_INFO) + MAX_FILENAME_SIZE;

    status = uefi_call_wrapper(
        dir->SetPosition,
        2, // Number of args
        dir,
        0 // Start from beginning
    );
    if (EFI_ERROR(status))
        return EXIT_FAILURE;
    info = AllocatePool(buffer_size);
    if (!info)
        return EXIT_FAILURE;
    while (1) {
        status = uefi_call_wrapper(
            dir->Read,
            3, // Number of args
            dir,
            &buffer_size,
            info
        );
        if (status == EFI_BUFFER_TOO_SMALL) {
            FreePool(info);
            info = AllocatePool(buffer_size);
            if (!info)
                return EXIT_FAILURE;
            status = uefi_call_wrapper(
                dir->Read,
                3, // Number of args
                dir,
                &buffer_size,
                info
            );
        }
        if (EFI_ERROR(status)) {
            FreePool(info);
            return EXIT_FAILURE;
        }
        if (buffer_size == 0)
            break; // End of directory
        Print(L"%s%s\n",
              info->FileName,
              (info->Attribute & EFI_FILE_DIRECTORY) ? L"/" : L"");
    }
    FreePool(info);
    return EXIT_SUCCESS;
}

void uefi_get_fs(struct fs *fs)
{
    fs->data = NULL;
    fs->init = (fs_init)uefi_init_fs;
    fs->list = (fs_list_directory)uefi_fs_list_directory;
}
