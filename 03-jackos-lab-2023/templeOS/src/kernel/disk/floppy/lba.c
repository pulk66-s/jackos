#include <disk/floppy.h>

/**
 * @brief               Convert LBA to CHS
 * @param[in]  lba      LBA
 * @param[out] cyl      Cylinder
 * @param[out] head     Head
 * @param[out] sector   Sector
 * ! 18 is given by copilot
*/
void lba_2_chs(uint32_t lba, uint16_t *cyl, uint16_t *head, uint16_t *sector)
{
    *cyl    = lba / (2 * 18);
    *head   = ((lba % (2 * 18)) / 18);
    *sector = ((lba % (2 * 18)) % 18 + 1);
}
