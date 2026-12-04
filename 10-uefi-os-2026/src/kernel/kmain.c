#include "kernel.h"

// Kernel entry point - this is what the bootloader jumps to
void _start(struct boot_info *binfo) __attribute__((section(".text.entry")));

void kmain(struct boot_info *binfo)
{
    struct framebuffer *fb = &binfo->fb;

    serial_init();
    serial_puts("JackOS kernel: hello from 64-bit\r\n");
    serial_puts("JackOS kernel: framebuffer ");
    serial_putnbr(fb->width);
    serial_putc('x');
    serial_putnbr(fb->height);
    serial_puts(", memory map ");
    serial_putnbr(binfo->mmap_size / binfo->mmap_desc_size);
    serial_puts(" entries\r\n");

    fb_clear(fb, fb_rgb(fb, 0x10, 0x20, 0x40));
    fb_puts(fb, 32, 32, "JackOS kernel: hello from 64-bit",
        fb_rgb(fb, 0xFF, 0xFF, 0xFF), 3);

    // Halt the CPU
    while(1) {
        __asm__ volatile("hlt");
    }
}

void _start(struct boot_info *binfo)
{
    // Call kernel main
    kmain(binfo);

    // Should never return, but halt just in case
    while(1) {
        __asm__ volatile("hlt");
    }
}
