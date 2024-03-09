#ifndef __JL_INC_FS_HEADER_H__
#define __JL_INC_FS_HEADER_H__

#include <types.h>
#include <fs/fat32/data.h>

/**
 * @brief   read the fat header from the boot sector.
 * @param   buffer  The buffer containing the boot sector.
 *                  The buffer must contains the whole boot sector.
 * @return  The fat header.
*/
struct fat32_header read_fat_header(uint8_t *buffer);

#endif
