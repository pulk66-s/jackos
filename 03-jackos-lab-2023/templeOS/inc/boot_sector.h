#ifndef __JL_INC_BOOT_SECTOR_H__
#define __JL_INC_BOOT_SECTOR_H__

#include <types.h>

/**
 * @brief   Read nb_bytes from the boot sector in the memory and store it in the buffer
 * @param   buffer      the buffer to store the boot sector, it must be at least nb_bytes long
 * @param   nb_bytes    the number of bytes to read from the boot sector
*/
void read_boot_sector(uint8_t *buffer, size_t nb_bytes);

#endif
