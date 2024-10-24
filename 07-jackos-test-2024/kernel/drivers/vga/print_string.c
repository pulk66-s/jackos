#include "../vga.h"

void vga_puts(
    int x,
    int y,
    const char *str,
    enum vga_color bg,
    enum vga_color fg
) {
    for (int i = 0; str[i]; i++, x++) {
        vga_putc(x, y, str[i], bg, fg);
    }
}
