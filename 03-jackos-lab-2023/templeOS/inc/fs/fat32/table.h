#ifndef __JL_INC_FS_FAT32_TABLE_H__
#define __JL_INC_FS_FAT32_TABLE_H__

#include <types.h>
#include <disk/ata.h>
#include <drivers/disk.h>

#define FAT32_FREE_CLUSTER      0x00000000
#define FAT32_END_OF_CLUSTER    0xFFFFFFF8
#define FAT32_BAD_CLUSTER       0xFFFFFFF7

/**
 * @brief   Initialize the FAT32 FAT (File Allocation Table).
 * @param   fat_sector_offset   The offset of the FAT in sectors.
 * @param   fat_size            The size of the FAT in sectors.
 * @param   nb_fat              The number of FAT to create for redundancy.
 * @param   disk                The disk drive.
*/
void fat32_init_fat(
    size_t fat_sector_offset,
    size_t fat_size,
    size_t nb_fat,
    struct disk_driver *disk
);

/**
 * @brief   Find a free cluster in the FAT.
 * @return  The index of the free cluster.
 *          If no free cluster is found, return FAT32_BAD_CLUSTER.
*/
uint32_t fat32_find_free_sector(void);

/**
 * @brief   Set a cluster in the FAT to the given value.
 * @param   cluster The index of the cluster to set.
 * @param   value   The value to set the cluster to.
 * @param   disk    The disk drive.
*/
void fat32_set_cluster(
    size_t cluster,
    uint32_t value,
    struct disk_driver *disk
);

/**
 * @brief   Get the lba address of a cluster in the FAT.
 * @param   cluster The index of the cluster to get.
 * @return  The lba address of the cluster.
*/
lba_t fat32_cluster_to_lba(size_t cluster);

uint32_t fat32_get_cluster(size_t cluster);

bool fat32_is_end_of_cluster(uint32_t cluster);

#endif
