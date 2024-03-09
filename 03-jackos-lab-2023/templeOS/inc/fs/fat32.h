#ifndef __JOS_INC_FS_FAT32_H__
#define __JOS_INC_FS_FAT32_H__

#include <types.h>
#include <fs/header.h>


/**
 * @brief   Initialise the fat32 and check if everything is correct.
 * @return  0 if everything is correct.
 * @return  -1 if it's FAT12 or FAT16.
*/
int fat32_init(void);

/**
 * @brief   Determine the location of the root directory in a FAT32 filesystem.
 * @param   root_ent_cnt    The number of root directory entries.
 *                          This number is given by the BPB_RootEntCnt field in the BPB
 *                          in the boot sector.
 * @param   bytes_per_sector    The number of bytes per sector.
 *                              This number is given by the BPB_BytsPerSec field in the BPB
 *                              in the boot sector.
*/
size_t fat32_calc_root_dir_sector(size_t root_ent_cnt, size_t bytes_per_sector);

/**
 * @brief   Determine the size of the FAT in a FAT32 filesystem.
 * @param   bpb_fat_sz_16   The size of the FAT in a FAT16 filesystem.
 *                          This number is given by the BPB_FATSz16 field in the BPB
 *                          in the boot sector.
 * @param   bpb_fat_sz_32   The size of the FAT in a FAT32 filesystem.
 *                          This number is given by the BPB_FATSz32 field in the BPB
 *                          in the boot sector.
 * @return  The size of the FAT in a FAT32 filesystem.
 * @return  0 if both bpb_fat_sz_16 and bpb_fat_sz_32 are 0 (ERROR).
*/
size_t fat32_fat_size_calc(size_t bpb_fat_sz_16, size_t bpb_fat_sz_32);

/**
 * @brief   Determine the number of sectors in the volume.
 * @param   bpb_tot_sec_16  The total number of sectors in the volume.
 *                          This number is given by the BPB_TotSec16 field in the BPB
 *                          in the boot sector.
 * @param   bpb_tot_sec_32  The total number of sectors in the volume.
 *                          This number is given by the BPB_TotSec32 field in the BPB
 *                          in the boot sector.
 * @return  The total number of sectors in the volume.
 * @return  0 if both bpb_tot_sec_16 and bpb_tot_sec_32 are 0 (ERROR).
*/
size_t fat32_calc_tot_sec(size_t bpb_tot_sec_16, size_t bpb_tot_sec_32);

/**
 * @brief   Determine the number of data sectors in the volume.
 * @param   tot_sec_32  The total number of sectors in the volume.
 *                      This number is calculated thanks to the fat32_calc_tot_sec function.
 * @param   bpb_rsvd_sec_cnt    The number of reserved sectors.
 *                              This number is given by the BPB_RsvdSecCnt field in the BPB
 *                              in the boot sector.
 * @param   bpb_num_fats        The number of FATs.
 *                              This number is given by the BPB_NumFATs field in the BPB
 *                              in the boot sector.
 * @param   fat_size            The size of the FAT.
 *                              This number is calculated thanks to the fat32_fat_size_calc function.
 * @param   root_dir_sectors    Th location of the root directory.
 *                              This number is calculated thanks to the fat32_calc_root_dir_sector function.
 * @return  The number of data sectors in the volume.
*/
size_t fat32_calc_data_sec(
    size_t tot_sec_32, 
    size_t bpb_rsvd_sec_cnt, 
    size_t bpb_num_fats, 
    size_t fat_size, 
    size_t root_dir_sectors
);

/**
 * @brief   Count the number of clusters in the volume.
 * @param   data_sec    The number of data sectors in the volume.
 *                      This number is calculated thanks to the fat32_calc_data_sec function.
 * @param   bpb_sec_per_clus    The number of sectors per cluster.
 *                              This number is given by the BPB_SecPerClus field in the BPB
 *                              in the boot sector.
 * @return  The number of clusters in the volume. Rounded down to the lower integer.
*/
size_t fat32_calc_clus_count(size_t data_sec, size_t bpb_sec_per_clus);

/**
 * @brief   Determine the type of FAT that we have
 * @param   cluster_count   The number of clusters in the volume.
 *                          This number is calculated thanks to the fat32_calc_clus_count function.
 * @return  0 if FAT12, 1 if FAT16, 2 if FAT32
*/
uint8_t fat32_fat_type(size_t cluster_count);

/**
 * @brief   Get the offset of a cluster in the FAT.
 * @param   cluster The cluster number.
 * @return  The offset of the cluster in the FAT.
*/
size_t fat32_get_cluster_fat_offset(size_t cluster);

#endif
