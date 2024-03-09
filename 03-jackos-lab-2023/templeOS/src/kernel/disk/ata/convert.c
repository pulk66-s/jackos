#include <disk/ata.h>

void convert_lba_to_chs(uint64_t lba, uint16_t *cylinder, uint8_t *head, uint8_t *sector)
{
    *cylinder = lba / (16 * 63);
    *head = (lba / 63) % 16;
    *sector = (lba % 63) + 1;
}

void convert_chs_to_lba(uint64_t *lba, uint16_t cylinder, uint8_t head, uint8_t sector)
{
    *lba = (cylinder * 16 + head) * 63 + sector - 1;
}
