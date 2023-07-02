#ifndef __JL_INC_DRIVERS_FS_H__
#define __JL_INC_DRIVERS_FS_H__

struct disk_driver;
struct fs_driver {
    char **(*list_dir)(struct disk_driver *drive, char *path);
};

#endif
