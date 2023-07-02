#include <display/vga.h>

void launch_vga_tests(void)
{
    struct vga_print_info infos = {
        .cursor = {
            .x = 0,
            .y = 0
        },
        .color = {
            .bg = VGA_COLOR_GREEN,
            .fg = VGA_COLOR_BLACK
        }
    };

    vga_printf("Hello World, this is tests", infos);
}
