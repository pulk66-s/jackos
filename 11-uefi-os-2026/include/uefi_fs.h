#ifndef __UEFI_BOOT_H__
    #define __UEFI_BOOT_H__

    #include <efi/efi.h>
    #include <efi/efilib.h>
    #include "fs.h"

struct uefi_fs {
    void *data;
    fs_init init;
};

struct uefi_fs_init {
    EFI_HANDLE image_handle;
    EFI_SYSTEM_TABLE *system_table;
};

void uefi_get_fs(struct fs *fs);
int uefi_fs_list_directory(struct fs *fs);

#endif
