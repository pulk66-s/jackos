#ifndef __JOS_INC_FS_H__
#define __JOS_INC_FS_H__

#include <types.h>
#include <disk/drive.h>

struct filesystem {
    char *path;
    char **(*list_dir)(struct disk_drive *drive, char *path);
    struct disk_drive *drive;
};

struct filesystem *fs_init(struct disk_drive *drive);

struct filesystem *fs_get_current(void);

#endif
