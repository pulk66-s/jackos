#ifndef __JL_INC_DISK_DRIVE_H__
#define __JL_INC_DISK_DRIVE_H__

#include <types.h>

#define DISK_DRIVE_NAME_MAX_LENGTH  32

typedef void (*disk_drive_read_function)(uint8_t *buffer, size_t lba, size_t count);
typedef void (*disk_drive_write_function)(uint8_t *buffer, size_t lba, size_t count);

struct disk_drive {
    char name[DISK_DRIVE_NAME_MAX_LENGTH];
    disk_drive_read_function read;
    disk_drive_write_function write;
};

struct disk_drive init_default_disk_drive(void);

#endif
