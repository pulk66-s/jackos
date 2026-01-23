#ifndef __FS_H__
#define __FS_H__

struct fs;

typedef int (*fs_init)(struct fs *fs, void *data);
typedef int (*fs_list_directory)(struct fs *fs);

struct fs {
    void *data;
    fs_init init;
    fs_list_directory list;
};

#endif
