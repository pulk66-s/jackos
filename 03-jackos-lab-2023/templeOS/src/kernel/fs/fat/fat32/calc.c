#include "fs/fat32.h"

/**
 * @brief   Determine the location of the root directory in a FAT32 filesystem.
 * @param   root_ent_cnt    The number of root directory entries.
 *                          This number is given by the BPB_RootEntCnt field in the BPB
 *                          in the boot sector.
 * @param   bytes_per_sector    The number of bytes per sector.
 *                              This number is given by the BPB_BytsPerSec field in the BPB
 *                              in the boot sector.
*/
size_t fat32_calc_root_dir_sector(size_t root_ent_cnt, size_t bytes_per_sector)
{
    return ((root_ent_cnt * 32) + (bytes_per_sector - 1)) / bytes_per_sector;
}
