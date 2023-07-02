#include <drivers/disk.h>
#include <lib/dict.h>

static dict_t *drivers = NULL;

static bool disk_driver_cmp(void *a, void *b)
{
    return (int)a == (int)b;
}

struct disk_driver *disk_get_driver(int id)
{
    return dict_get(&drivers, disk_driver_cmp, (void *)id);
}

int disk_add_driver(struct disk_driver *driver)
{
    return dict_push(&drivers, (void *)driver->id, driver);
}
