#include <display/vga.h>

static vga_entry_t *vga_buffer = (vga_entry_t *)VGA_ADDRESS;

void vga_clear(void)
{
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i].data = 0;
    }
}
