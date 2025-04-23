#ifndef __APEOS_DRIVERS_VGA_H__
#define __APEOS_DRIVERS_VGA_H__

void vga_putc(char c, int x, int y);
void vga_puts(const char *str, int x, int y);
void vga_putn(int n, int x, int y);
void vga_puthex(int n, int x, int y);

void vga_clean();

void vga_set_cursor(int x, int y);

char get_char(int x, int y);

#endif
