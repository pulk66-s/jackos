#include <fs.h>
#include <fs/fat32.h>
#include <mem/heap.h>

static struct filesystem *global_fs = NULL;

struct filesystem *fs_init(struct disk_drive *drive)
{
    if (!(global_fs = malloc(sizeof(struct filesystem))))
        return NULL;
    if (fat32_init(drive) < 0) {
        free(global_fs);
        return NULL;
    }
    if (!(global_fs->path = malloc(sizeof(char) * 2)))
        return NULL;
    global_fs->path[0] = '/';
    global_fs->path[1] = '\0';
    global_fs->drive = drive;
    global_fs->list_dir = fat32_list_dir;
    return global_fs;
}

struct filesystem *fs_get_current(void)
{
    return global_fs;
}
