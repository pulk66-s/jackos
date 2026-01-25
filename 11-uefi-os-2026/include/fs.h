#ifndef __FS_H__
#define __FS_H__

#include "types.h"
#include <efi/efi.h>

#define DECL_FS_VTABLE(NAME, FS, FILE, DATA) \
    typedef int (*_##NAME##_fs_init)(FS *fs, DATA *data); \
    typedef int (*_##NAME##_fs_list_directory)(FS *fs); \
    typedef int (*_##NAME##_fs_open_file)(FS *fs, const CHAR16 *path, FILE *file); \
    typedef int (*_##NAME##_fs_read_file)(FS *fs, FILE *file, size_t req_size); \
    typedef int (*_##NAME##_fs_close_file)(FS *fs, FILE *file); \
    typedef int (*_##NAME##_fs_get_file_size)(FS *fs, FILE *file, size_t *size);

#define FS_VTABLE(NAME) \
    _##NAME##_fs_init init; \
    _##NAME##_fs_list_directory list; \
    _##NAME##_fs_read_file read; \
    _##NAME##_fs_open_file open; \
    _##NAME##_fs_close_file close; \
    _##NAME##_fs_get_file_size size_of;

struct fs;

struct file {
    void *data;
    char *path;
    uint8_t *content;
};

DECL_FS_VTABLE(fs, struct fs, struct file, void *)

struct fs {
    void *data;
    FS_VTABLE(fs)
};

#endif
