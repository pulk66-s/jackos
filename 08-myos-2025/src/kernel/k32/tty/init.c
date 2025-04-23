#include "tty.h"
#include "drivers/vga.h"
#include "drivers/ps2.h"

void set_cursor(struct tty *tty, int x, int y) {
    tty->x = x;
    tty->y = y;
    vga_set_cursor(x, y);
}

void print_prompt(struct tty *tty) {
    vga_puts("> ", tty->x, tty->y);
    set_cursor(tty, tty->x + 2, tty->y);
}

void print_char(struct tty *tty, char c) {
    if (c == '\n') {
        tty->y++;
        tty->x = 0;
    } else if (c == '\b') {
        if (tty->x > 0) {
            tty->x--;
            vga_putc(' ', tty->x, tty->y);
        }
    } else {
        vga_putc(c, tty->x, tty->y);
        tty->x++;
    }
    set_cursor(tty, tty->x, tty->y);
}

void init_tty(struct tty *tty) {
    vga_clean();
    print_prompt(tty);

    char scancode_to_key[128] =  {
        [0x10] = 'a', [0x11] = 'z', [0x12] = 'e', [0x13] = 'r', [0x14] = 't',
        [0x15] = 'y', [0x16] = 'u', [0x17] = 'i', [0x18] = 'o', [0x19] = 'p',
        [0x1E] = 'q', [0x1F] = 's', [0x20] = 'd', [0x21] = 'f', [0x22] = 'g',
        [0x23] = 'h', [0x24] = 'j', [0x25] = 'k', [0x26] = 'l', [0x27] = 'm',
        [0x2C] = 'w', [0x2D] = 'x', [0x2E] = 'c', [0x2F] = 'v', [0x30] = 'b',
        [0x31] = 'n', [0x39] = ' ', [0x0E] = '\b'
    };

    while (1) {
        unsigned char code = read_scancode();
        char key = scancode_to_key[code];

        if (key) {
            print_char(tty, key);
        }
    }
}
