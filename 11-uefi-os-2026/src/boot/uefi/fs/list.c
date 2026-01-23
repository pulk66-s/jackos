#include "uefi_fs.h"

#define MAX_FILENAME_NB_CHAR    128
#define UNICODE_SIZE            2
#define MAX_FILENAME_SIZE       (MAX_FILENAME_NB_CHAR * UNICODE_SIZE)

int uefi_fs_list_directory(struct fs *fs)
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