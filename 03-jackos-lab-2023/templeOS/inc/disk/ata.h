#ifndef __JL_INC_DISK_ATA_H__
#define __JL_INC_DISK_ATA_H__

#include <types.h>

typedef size_t  lba_t;

/**
 * @brief   Reads one sector from the disk thanks to the ATA protocol.
 * @param   buffer  The buffer to store the data.
 * @param   lba     The LBA of the sector to read.
 * @return  void
*/
void ata_lba_read_one(uint8_t *buffer, lba_t lba);
void ata_lba_read(uint8_t *buffer, lba_t lba, size_t count);

/**
 * @brief   Writes one sector to the disk thanks to the ATA protocol.
 * @param   buffer  The buffer to store the data.
 * @param   lba     The LBA of the sector to write.
 * @return  void
*/
void ata_lba_write_one(uint8_t *buffer, lba_t lba);
void ata_lba_write(uint8_t *buffer, lba_t lba, size_t count);

void convert_lba_to_chs(lba_t lba, uint16_t *cylinder, uint8_t *head, uint8_t *sector);

void convert_chs_to_lba(lba_t *lba, uint16_t cylinder, uint8_t head, uint8_t sector);

#endif
