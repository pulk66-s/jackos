#include "../vga.h"

void vga_puts(
    int x,
    int y,
    const char *str,
    enum vga_color bg,
    enum vga_color fg
) {
    uint8_t *buff = (uint8_t *)VGA_ADDRESS;
    int coord = (y * VGA_WIDTH + x) * 2;

    for (int i = 0; str[i]; i++, coord += 2) {
        buff[coord] = str[i];
        buff[coord + 1] = fg | bg << 4;
    }
}
