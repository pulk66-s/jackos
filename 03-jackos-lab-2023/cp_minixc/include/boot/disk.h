/**
 * @file    This file contains everything about the boot process. It contains function
 * prototypes, types, macros and everything needed to load the kernel into memory
*/

#ifndef __JL_BOOT_DISK_H__
#define __JL_BOOT_DISK_H__

#include "lib.h"

#define PIC_DISK_STATUS     0x1F7
#define PIC_DISK_SECTOR     0x1F2
#define PIC_DISK_LBA_LOW    0x1F3
#define PIC_DISK_LBA_MID    0x1F4
#define PIC_DISK_LBA_HIGH   0x1F5
#define PIC_DISK_DEVICE     0x1F6
#define PIC_DISK_CMD        0x1F7
#define PIC_DISK_READ       0x20
#define PIC_DISK_READY      1 << 6

/**
 * @brief           Check if the file starting at the given sector is a valid ELF
 *                  file or not.
 * @param   sector  The sector where the file starts
 * @return          1 if the file is a valid ELF file, 0 otherwise
*/
int is_elf_file(uint32_t sector);

/**
 * @brief           Read n sectors from the disk into the given buffer
 * @param   buffer  The buffer where to read the sectors
 * @param   lba     The starting sector
 * @param   n       The number of sectors to read
 * ! The buffer must be big enough to hold n sectors
*/
void read_sectors(void *buffer, uint32_t lba, uint32_t n);

/**
 * @brief   Wait until the disk is ready
*/
void wait_disk(void);

#endif
