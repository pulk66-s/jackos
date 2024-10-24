#include "../vga.h"
#include "color.h"
#include "types.h"

void vga_putc(
    int x,
    int y,
    char c,
    enum vga_color bg,
    enum vga_color fg
) {
    uint8_t *buffer = (uint8_t *)VGA_ADDRESS;

    buffer[y * VGA_WIDTH + x] = c;
    buffer[y * VGA_WIDTH + x + 1] = c;
    buffer[y * VGA_WIDTH + x + 1] = fg | bg << 4;
}
