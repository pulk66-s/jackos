#include <tests.h>
#include <display/vga.h>

static struct vga_print_info error_vga_info = {
    .cursor = { .x = 0, .y = 0 },
    .color = { .fg = VGA_COLOR_WHITE, .bg = VGA_COLOR_RED },
};

int test_error(const char *msg)
{
    vga_prints(msg, error_vga_info);
    error_vga_info.cursor.y++;
    return 1;
}
