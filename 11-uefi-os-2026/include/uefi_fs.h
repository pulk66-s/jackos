#ifndef __UEFI_BOOT_H__
    #define __UEFI_BOOT_H__

    #include <efi/efi.h>
    #include <efi/efilib.h>
    #include "fs.h"

struct uefi_fs;
struct uefi_fs_init {
    EFI_HANDLE image_handle;
    EFI_SYSTEM_TABLE *system_table;
};

struct uefi_file {
    EFI_FILE_PROTOCOL *protocol;
    char *path;
    char *content;
};

DECL_FS_VTABLE(uefi, struct uefi_fs, struct uefi_file, struct uefi_fs_init)

struct uefi_fs {
    EFI_FILE_PROTOCOL *root;
    FS_VTABLE(uefi)
};

void uefi_get_fs(struct uefi_fs *fs);
int uefi_fs_list_directory(struct uefi_fs *fs);
int uefi_fs_read_file(struct uefi_fs *fs, struct uefi_file *file, size_t req_size);
int uefi_fs_open_file(struct uefi_fs *fs, const CHAR16 *path, struct uefi_file *file);
int uefi_fs_size_of_file(struct uefi_fs *fs, struct uefi_file *file, size_t *size);
int uefi_fs_close_file(struct uefi_fs *fs, struct uefi_file *file);

#endif
