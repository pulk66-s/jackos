#include <disk/drive.h>
#include <disk/ata.h>

struct disk_drive init_default_disk_drive(void)
{
    return (struct disk_drive) {
        .name = "ATA",
        .read = ata_lba_read,
        .write = ata_lba_write
    };
}
