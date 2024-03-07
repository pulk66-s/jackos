#include <boot/disk.h>
#include <drivers/pic.h>

/**
 * @brief           Check if the file starting at the given sector is a valid ELF
 *                  file or not.
 * @param   sector  The sector where the file starts
 * @return          1 if the file is a valid ELF file, 0 otherwise
*/
int is_elf_file(uint32_t sector)
{
    return 0;
}

/**
 * @brief           Read n sectors from the disk into the given buffer
 * @param   buffer  The buffer where to read the sectors
 * @param   lba     The starting sector
 * @param   n       The number of sectors to read
*/
void read_sectors(void *buffer, uint32_t lba, uint32_t n)
{
    wait_disk();
    pic_write(PIC_DISK_SECTOR, n);
    pic_write(PIC_DISK_LBA_LOW, lba & 0xFF);
    pic_write(PIC_DISK_LBA_MID, (lba >> 8) & 0xFF);
    pic_write(PIC_DISK_LBA_HIGH, (lba >> 16) & 0xFF);
    pic_write(PIC_DISK_DEVICE, 0xE0 | ((lba >> 24) & 0xF));
    pic_write(PIC_DISK_CMD, PIC_DISK_READ);
}

/**
 * @brief   Wait until the disk is ready
*/
void wait_disk(void)
{
    while ((pic_read(PIC_DISK_STATUS) & 0xC0) != PIC_DISK_READY);
}
