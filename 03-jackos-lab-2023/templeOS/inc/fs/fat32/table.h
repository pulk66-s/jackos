#ifndef __JL_INC_FS_FAT32_TABLE_H__
#define __JL_INC_FS_FAT32_TABLE_H__

#include <types.h>

/**
 * @brief   Initialize the FAT32 FAT (File Allocation Table).
 * @param   fat_sector_offset   The offset of the FAT in sectors.
 * @param   fat_size            The size of the FAT in sectors.
*/
void fat32_init_fat(size_t fat_sector_offset, size_t fat_size);

#endif
