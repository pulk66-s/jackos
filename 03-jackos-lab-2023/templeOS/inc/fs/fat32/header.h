#ifndef __JL_INC_FS_HEADER_H__
#define __JL_INC_FS_HEADER_H__

#include <types.h>
#include <fs/fat32/data.h>

void fat32_init_header(uint8_t *boot_sector);

struct fat32_header *fat32_get_header(void);

#endif
