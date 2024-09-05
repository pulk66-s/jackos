#ifndef __JL_INC_MMU_H__
#define __JL_INC_MMU_H__

/**
 * Memory layout of iso file. this file contains all the informations of sector
 * mapping
*/

// Boot sector informations
#define BOOT_SECTOR_START   0
#define BOOT_SECTOR_SIZE    3
#define BOOT_SECTOR_END     (BOOT_START + BOOT_SIZE)

// Kernel sector informations
#define KERNEL_SECTOR_START BOOT_SECTOR_END
#define KERNEL_SECTOR_SIZE  1 // TODO: check the good value

#endif
