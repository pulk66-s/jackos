#include <fs/fat32.h>

static size_t fat32_fat_sector_offset;
static size_t fat32_fat_size;
// static uint32_t *fat32_fat = NULL;

/**
 * @brief   Initialize the FAT32 FAT (File Allocation Table).
 * @param   fat_sector_offset   The offset of the FAT in sectors.
 * @param   fat_size            The size of the FAT in sectors.
*/
void fat32_init_fat(size_t fat_sector_offset, size_t fat_size)
{
    fat32_fat_sector_offset = fat_sector_offset;
    fat32_fat_size = fat_size;
    // fat32_fat = (uint32_t *)malloc(fat_size * 512);
}
