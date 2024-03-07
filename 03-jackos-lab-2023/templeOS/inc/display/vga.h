#ifndef __JOS_INC_DISPLAY_VGA_H__
#define __JOS_INC_DISPLAY_VGA_H__

#include <types.h>
#include <stdarg.h>

#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH   80
#define VGA_HEIGHT  25

// All the colors in the VGA palette
typedef enum {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE = 1,
    VGA_COLOR_GREEN = 2,
    VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4,
    VGA_COLOR_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GREY = 7,
    VGA_COLOR_DARK_GREY = 8,
    VGA_COLOR_LIGHT_BLUE = 9,
    VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_LIGHT_BROWN = 14,
    VGA_COLOR_WHITE = 15,
} vga_color_t;

union vga_color {
    struct {
        uint8_t fg: 4;
        uint8_t bg: 4;
    } __attribute__((packed));
    uint8_t data;
};

typedef union {
    struct {
        uint8_t character;
        union vga_color color;
    } __attribute__((packed));
    uint16_t data;
} vga_entry_t;

struct vga_print_info {
    struct {
        uint8_t x;
        uint8_t y;
    } cursor;
    union vga_color color;
};

void init_vga_tty(void);

// Manipulate
void vga_clear(void);

// print
size_t vga_printc(char c, struct vga_print_info info);
size_t vga_prints(const char *str, struct vga_print_info info);
// Decimal
size_t vga_printn(int n, struct vga_print_info info);
// Hexadecimal
size_t vga_printx(size_t n, struct vga_print_info info);
// Pointer
size_t vga_printp(void *p, struct vga_print_info info);
// Binary
size_t vga_printb(size_t n, struct vga_print_info info);
size_t vga_printf(const char *format, struct vga_print_info info, ...);

#endif
