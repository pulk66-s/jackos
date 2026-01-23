#ifndef __FS_H__
#define __FS_H__

#include "types.h"

struct fs;

typedef int (*fs_init)(struct fs *fs, void *data);
typedef int (*fs_list_directory)(struct fs *fs);
typedef int (*fs_read_file)(struct fs *fs, const char *path, void **buffer, size_t *size);

struct fs {
    void *data;
    fs_init init;
    fs_list_directory list;
    fs_read_file read;
};

#endif
