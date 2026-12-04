#ifndef __KERNEL_H__
    #define __KERNEL_H__

    #include "types.h"
    #include "boot.h"

    #define COM1    0x3F8

void serial_init(void);
void serial_putc(char c);
void serial_puts(const char *str);
void serial_putnbr(uint64_t nb);

void fb_clear(struct framebuffer *fb, uint32_t color);
void fb_puts(struct framebuffer *fb, uint32_t x, uint32_t y,
    const char *str, uint32_t color, uint32_t scale);
uint32_t fb_rgb(struct framebuffer *fb, uint8_t r, uint8_t g, uint8_t b);

#endif
