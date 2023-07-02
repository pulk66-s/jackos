#include <tty.h>
#include <display/vga.h>
#include <drivers/disk.h>
#include <drivers/fs.h>
#include <mem/heap.h>

static char *get_path_buffer(char *buffer)
{
    buffer += 3;
    for (; buffer[0] == ' '; buffer++);

    size_t size = 0;

    for (; buffer[size] != ' ' && buffer[size] != '\0'; size++);

    char *path = malloc(sizeof(char) * (size + 1));

    for (size_t i = 0; i < size; i++)
        path[i] = buffer[i];
    path[size] = '\0';
    return path;
}

void vga_ls_command(char *buffer, struct vga_print_info *info)
{
    char *path = get_path_buffer(buffer);
    struct disk_driver *disk = disk_get_driver(0);
    struct fs_driver *fs = disk->fs;
    char **names = fs->list_dir(disk, path);

    for (size_t i = 0; names[i] != NULL; i++) {
        update_print_info(vga_prints(names[i], *info));
        vga_tty_newline();
    }
    free(path);
}
