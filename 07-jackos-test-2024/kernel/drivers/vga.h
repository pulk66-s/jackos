#ifndef __JOS_VGA_H__
    #define __JOS_VGA_H__

    #include "vga/color.h"

    #define VGA_ADDRESS 0xB8000
    #define VGA_HEIGHT  25
    #define VGA_WIDTH   80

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
