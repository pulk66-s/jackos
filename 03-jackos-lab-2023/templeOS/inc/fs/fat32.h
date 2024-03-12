#ifndef __JOS_INC_FS_FAT32_H__
#define __JOS_INC_FS_FAT32_H__

#include <types.h>
#include <drivers/disk.h>

#include <fs/fat32/header.h>
#include <fs/fat32/calc.h>
#include <fs/fat32/data.h>
#include <fs/fat32/table.h>
#include <fs/fat32/directory.h>

/**
 * @brief   Initialise the fat32 and check if everything is correct.
 * @return  0 if everything is correct.
 * @return  -1 if it's FAT12 or FAT16.
*/
int fat32_init(struct disk_driver *disk);

/**
 * @brief   Determine the type of FAT that we have
 * @param   cluster_count   The number of clusters in the volume.
 *                          This number is calculated thanks to the fat32_calc_clus_count function.
 * @return  0 if FAT12, 1 if FAT16, 2 if FAT32
*/
uint8_t fat32_fat_type(size_t cluster_count);

/**
 * @brief   List the content of a directory in the given path
 * @param   dirve   The disk drive
 * @param   path    The path of the directory to list
 * @return  A list of strings containing the names of the files in the directory
*/
char **fat32_list_dir(struct disk_driver *drive, char *path);

#endif
