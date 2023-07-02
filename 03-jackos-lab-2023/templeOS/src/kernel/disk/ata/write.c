#include <disk/ata.h>
#include <pic.h>

#define ATA_PRIMARY_DATA         0x1F0
#define ATA_PRIMARY_ERR          0x1F1
#define ATA_PRIMARY_SECCOUNT     0x1F2
#define ATA_PRIMARY_LBA_LO       0x1F3
#define ATA_PRIMARY_LBA_MID      0x1F4
#define ATA_PRIMARY_LBA_HI       0x1F5
#define ATA_PRIMARY_DRIVE_HEAD   0x1F6
#define ATA_PRIMARY_COMM_REGSTAT 0x1F7
#define ATA_PRIMARY_ALTSTAT_DCR  0x3F6

/**
 * @brief   Writes one sector to the disk thanks to the ATA protocol.
 * @param   buffer  The buffer to store the data.
 * @param   lba     The LBA of the sector to write.
 * @return  void
*/
void ata_lba_write_one(uint8_t *buffer, size_t lba)
{
    // Select the drive
    outb(ATA_PRIMARY_DRIVE_HEAD, 0x40);                     // Select master
    outb(ATA_PRIMARY_SECCOUNT, (1 >> 8) & 0xFF ); // sectorcount high
    outb(ATA_PRIMARY_LBA_LO, (lba >> 24) & 0xFF);           // LBA4
    outb(ATA_PRIMARY_SECCOUNT, 1 & 0xFF);         // sectorcount low
    outb(ATA_PRIMARY_LBA_LO, lba & 0xFF);                   // LBA1
    outb(ATA_PRIMARY_LBA_MID, (lba >> 8) & 0xFF);           // LBA2
    outb(ATA_PRIMARY_LBA_HI, (lba >> 16) & 0xFF);           // LBA3
    outb(ATA_PRIMARY_COMM_REGSTAT, 0x34);                   // READ SECTORS EXT

    // Wait for the drive to be ready
    while (!(inb(0x1F7) & 0x08));

    // Write the data
    outsl(0x1F0, buffer, 128);
    outb(ATA_PRIMARY_COMM_REGSTAT, 0xE7);
    // Poll for BSY.
    while(inb(ATA_PRIMARY_COMM_REGSTAT) & (1 << 7)) {}
}

void ata_lba_write(uint8_t *buffer, size_t lba, size_t count)
{
    for (size_t i = 0; i < count; i++) {
        ata_lba_write_one(buffer + (i * 512), lba + i);
    }
}
