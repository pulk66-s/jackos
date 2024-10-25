#include "drivers/vga.h"

void kmain()
{
    vga_putc(3, 3, 'X', VGA_BLACK, VGA_WHITE);
    vga_puts(0, 0, "Hello World", VGA_BLACK, VGA_WHITE);
    for (;;);
}
