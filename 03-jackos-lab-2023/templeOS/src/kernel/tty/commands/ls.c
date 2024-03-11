#include <tty.h>
#include <fs.h>
#include <display/vga.h>

void vga_ls_command(char *buffer, struct vga_print_info *info)
{
    struct filesystem *fs = fs_get_current();
    char **names = fs->list_dir(fs->drive, fs->path);

    for (size_t i = 0; names[i] != NULL; i++) {
        update_print_info(vga_prints(names[i], *info));
        vga_tty_newline();
    }
}
