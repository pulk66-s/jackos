#include <tty.h>
#include <display/vga.h>

void vga_clear_command(char *buffer, struct vga_print_info *info)
{
    tty_vga_clear();
}
