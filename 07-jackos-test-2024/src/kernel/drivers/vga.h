#ifndef __JOS_KERNEL_DRIVERS_VGA_H__
    #define __JOS_KERNEL_DRIVERS_VGA_H__

    #include "types.h"

    #define VGA_WIDTH   80
    #define VGA_HEIGHT  25
    #define VGA_ADDRESS 0xB8000

enum vga_color {
    VGA_BLACK = 0,
    VGA_BLUE = 1,
    VGA_GREEN = 2,
    VGA_CYAN = 3,
    VGA_RED = 4,
    VGA_MAGENTA = 5,
    VGA_BROWN = 6,
    VGA_LIGHT_GREY = 7,
    VGA_DARK_GREY = 8,
    VGA_LIGHT_BLUE = 9,
    VGA_LIGHT_GREEN = 10,
    VGA_LIGHT_CYAN = 11,
    VGA_LIGHT_RED = 12,
    VGA_LIGHT_MAGENTA = 13,
    VGA_LIGHT_BROWN = 14,
    VGA_WHITE = 15,
};

void vga_putc(
    int x,
    int y,
    char c,
    enum vga_color bg,
    enum vga_color fg
);

void vga_puts(
    int x,
    int y,
    const char *str,
    enum vga_color bg,
    enum vga_color fg
);

#endif
