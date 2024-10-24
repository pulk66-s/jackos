#include "drivers/vga.h"

void kernel_main()
{
    vga_puts(0, 0, "Hello World", VGA_COLOR_BLACK, VGA_COLOR_WHITE);
}