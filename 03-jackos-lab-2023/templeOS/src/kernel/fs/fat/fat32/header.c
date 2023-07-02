#include <fs/fat32.h>
#include <display/vga.h>

static struct fat32_header fat32_boot_sector_header;

/**
 * @brief   read the fat header from the boot sector.
 * @param   buffer  The buffer containing the boot sector.
 *                  The buffer must contains the whole boot sector.
 * @return  The fat header.
 * @warning The buffer must be at least 90 bytes long.
 * @warning The conversion is just a cast, the header can be unaligned.
 */
static struct fat32_header read_fat_header(uint8_t *boot_sector)
{
    return *(struct fat32_header *)boot_sector;
}

void fat32_init_header(uint8_t *boot_sector)
{
    fat32_boot_sector_header = read_fat_header(boot_sector);
}

struct fat32_header *fat32_get_header(void)
{
    return &fat32_boot_sector_header;
}
