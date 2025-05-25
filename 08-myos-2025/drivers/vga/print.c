#include "drivers/vga.h"

void vga_putc(char c, int x, int y) {
    char *VGA = (char *)0xB8000 + (y * 80 + x) * 2; // VGA memory starts at 0xB8000
    VGA[0] = c;
    VGA[1] = 0x0F; // White on black
}

void vga_puts(const char *str, int x, int y) {
    for (int i = 0; str[i]; i++) {
        vga_putc(str[i], x, y);
        x++;
        if (x > 80) {
            y++;
            x %= 80;
        }
    }
}

void vga_putn(int n, int x, int y) {
    char buffer[12]; // Enough for 32-bit integer
    int i = 0;
    if (n < 0) {
        vga_putc('-', x, y);
        x++;
        n = -n;
    }
    do {
        buffer[i++] = (n % 10) + '0';
        n /= 10;
    } while (n > 0);
    for (int j = i - 1; j >= 0; j--) {
        vga_putc(buffer[j], x, y);
        x++;
    }
}

void vga_puthex(int n, int x, int y) {
    char buffer[9]; // Enough for 32-bit hex
    int i = 0;
    do {
        int digit = n & 0xF;
        buffer[i++] = (digit < 10) ? (digit + '0') : (digit - 10 + 'A');
        n >>= 4;
    } while (n > 0);
    for (int j = i - 1; j >= 0; j--) {
        vga_putc(buffer[j], x, y);
        x++;
    }
}

void vga_clean() {
    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 80; x++) {
            vga_putc(' ', x, y);
        }
    }
}

char get_char(int x, int y) {
    char *VGA = (char *)0xB8000 + (y * 80 + x) * 2; // VGA memory starts at 0xB8000
    return VGA[0];
}
