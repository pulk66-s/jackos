#ifndef __JL_INC_FS_FAT32_DIRECTORY_H__
#define __JL_INC_FS_FAT32_DIRECTORY_H__

#include <drivers/disk.h>

void fat32_init_root_directory(struct disk_driver *disk);

#endif
