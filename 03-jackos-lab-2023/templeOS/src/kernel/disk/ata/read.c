#include <disk/ata.h>
#include <pic.h>

/**
 * @brief   Reads one sector from the disk thanks to the ATA protocol.
 * @param   buffer  The buffer to store the data.
 * @param   lba     The LBA of the sector to read.
 * @return  void
*/
void ata_lba_read_one(uint8_t *buffer, size_t lba)
{
    // Select the drive
    outb(0x1F6, 0xE0 | ((lba >> 24) & 0xF));
    outb(0x1F2, 1);
    outb(0x1F3, (uint8_t)lba);
    outb(0x1F4, (uint8_t)(lba >> 8));
    outb(0x1F5, (uint8_t)(lba >> 16));
    outb(0x1F7, 0x20);

    // Wait for the drive to be ready
    while (!(inb(0x1F7) & 0x08));

    // Read the data
    insl(0x1F0, buffer, 128);
}

void ata_lba_read(uint8_t *buffer, size_t lba, size_t count)
{
    for (size_t i = 0; i < count; i++) {
        ata_lba_read_one(buffer + (i * 512), lba + i);
    }
}
