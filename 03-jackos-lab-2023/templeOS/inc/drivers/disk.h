#ifndef __JL_INC_DRIVERS_DISK_H__
#define __JL_INC_DRIVERS_DISK_H__

#include <types.h>
#include <drivers/fs.h>

typedef void (*disk_driver_read_function)(uint8_t *buffer, size_t lba, size_t count);
typedef void (*disk_driver_write_function)(uint8_t *buffer, size_t lba, size_t count);

struct disk_driver {
    int id;
    struct fs_driver *fs;
    disk_driver_read_function read;
    disk_driver_write_function write;
};

struct disk_driver *disk_get_driver(int id);
int disk_add_driver(struct disk_driver *driver);

#endif
