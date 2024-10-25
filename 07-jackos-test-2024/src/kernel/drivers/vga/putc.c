#include "../vga.h"

void vga_putc(
    int x,
    int y,
    char c,
    enum vga_color bg,
    enum vga_color fg
) {
    uint8_t *vga_buffer = (uint8_t *)VGA_ADDRESS;
    int coord = (y * VGA_WIDTH + x) * 2;

    vga_buffer[coord] = c;
    vga_buffer[coord + 1] = fg | bg << 4;
}
