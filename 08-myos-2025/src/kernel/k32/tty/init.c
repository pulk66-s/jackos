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

void print_string(struct tty *tty, const char *str, int x, int y) {
    for (int i = 0; str[i] != '\0'; i++) {
        vga_putc(str[i], x + i, y);
        tty->x++;
    }
    set_cursor(tty, tty->x, y);
}

void print_number(struct tty *tty, int n, int x, int y) {
    char buffer[12];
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
        vga_putc(buffer[j], x + j, y);
    }
    set_cursor(tty, x + i, y);
}

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

int strncmp(const char *s1, const char *s2, int n) {
    while (n && *s1 && (*s1 == *s2)) {
        s1++;
        s2++;
        n--;
    }
    return n ? *(unsigned char *)s1 - *(unsigned char *)s2 : 0;
}

int strlen(const char *s) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

int hex_to_int(const char *hex) {
    int result = 0;
    while (*hex) {
        result <<= 4;
        if (*hex >= '0' && *hex <= '9') {
            result += *hex - '0';
        } else if (*hex >= 'A' && *hex <= 'F') {
            result += *hex - 'A' + 10;
        } else if (*hex >= 'a' && *hex <= 'f') {
            result += *hex - 'a' + 10;
        }
        hex++;
    }
    return result;
}

void run_x_cmd(struct tty *tty, const char *command) {
    int index = 0;
    char hex_address[80] = {0};
    int real_address = 0;
    void *address = 0;
    unsigned char addr_value = 0;

    for (; command[index] != ' '; index++);
    index++;
    for (int i = 0; command[index] != '\0'; i++, index++) {
        hex_address[i] = command[index];
    }
    hex_address[index] = '\0';
    real_address = hex_to_int(hex_address);
    print_number(tty, real_address, tty->x, tty->y);
    address = (void *)real_address;
    addr_value = *(unsigned char *)address;
    tty->y++;
    tty->x = 0;
    print_number(tty, addr_value, tty->x, tty->y);
}

void launch_command(struct tty *tty, const char *command) {
    if (strcmp(command, "hello") == 0) {
        print_string(tty, "Hello, World!", tty->x, tty->y);
        tty->y++;
        tty->x = 0;
        print_prompt(tty);
    } else if (strcmp(command, "clear") == 0) {
        vga_clean();
        tty->x = 0;
        tty->y = 0;
        print_prompt(tty);
    } else if (strncmp(command, "x", 1) == 0) {
        run_x_cmd(tty, command);
        tty->y++;
        tty->x = 0;
        print_prompt(tty);
    } else {
        print_string(tty, "Unknown command ", tty->x, tty->y);
        print_string(tty, command, tty->x, tty->y);
        tty->y++;
        tty->x = 0;
        print_prompt(tty);
    }
}

void interpret_command(struct tty *tty) {
    char buff[80] = {0};
    int startX = 2;
    int startY = tty->y;

    for (int i = 0; i < tty->x - startX; i++) {
        buff[i] = get_char(startX + i, startY);
        if (buff[i] == '\0')
            break;
    }
    tty->y++;
    tty->x = 0;
    launch_command(tty, buff);
}

void print_char(struct tty *tty, char c) {
    if (c == '\b') {
        if (tty->x > 2) {
            tty->x--;
            vga_putc(' ', tty->x, tty->y);
        }
    } else if (c == '\n') {
        interpret_command(tty);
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
        [0x31] = 'n', [0x39] = ' ', [0x0E] = '\b', [0x1C] = '\n'
    };
    char upper_scancode_to_key[128] =  {
        [0x02] = '1', [0x03] = '2', [0x04] = '3', [0x05] = '4', [0x06] = '5',
        [0x07] = '6', [0x08] = '7', [0x09] = '8', [0x0A] = '9', [0x0B] = '0',
        [0x10] = 'A', [0x11] = 'Z', [0x12] = 'E', [0x13] = 'R', [0x14] = 'T',
        [0x15] = 'Y', [0x16] = 'U', [0x17] = 'I', [0x18] = 'O', [0x19] = 'P',
        [0x1E] = 'Q', [0x1F] = 'S', [0x20] = 'D', [0x21] = 'F', [0x22] = 'G',
        [0x23] = 'H', [0x24] = 'J', [0x25] = 'K', [0x26] = 'L', [0x27] = 'M',
        [0x2C] = 'W', [0x2D] = 'X', [0x2E] = 'C', [0x2F] = 'V', [0x30] = 'B',
        [0x31] = 'N', [0x39] = ' ', [0x0E] = '\b', [0x1C] = '\n'
    };
    int shift_pressed = 0;

    while (1) {
        unsigned char code = read_scancode();
        char key = shift_pressed ? upper_scancode_to_key[code] : scancode_to_key[code];

        if (code == 42)
            shift_pressed = 1;
        else if (code == 170)
            shift_pressed = 0;
        if (code < 128 && key)
            print_char(tty, key);
    }
}
