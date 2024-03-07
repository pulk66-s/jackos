#include <display/vga.h>

static vga_entry_t *vga_buffer = (vga_entry_t *)VGA_ADDRESS;

static void check_newline(struct vga_print_info *info)
{
    if (info->cursor.x >= VGA_WIDTH) {
        info->cursor.x = 0;
        info->cursor.y++;
    }
    if (info->cursor.y >= VGA_HEIGHT) {
        info->cursor.x = 0;
        info->cursor.y = 0;
    }
}

size_t vga_printc(char c, struct vga_print_info info)
{
    size_t index = info.cursor.y * VGA_WIDTH + info.cursor.x;
    vga_entry_t *entry = &vga_buffer[index];

    entry->character = c;
    entry->color = info.color;
    return 1;
}

size_t vga_prints(const char *str, struct vga_print_info info)
{
    size_t index = info.cursor.y * VGA_WIDTH + info.cursor.x;
    vga_entry_t *entry = NULL;
    size_t len = 0;

    for (size_t i = 0; str[i]; i++) {
        entry = &vga_buffer[index + i];
        entry->character = str[i];
        entry->color = info.color;
        len++;
    }
    return len;
}

static size_t invert_number(size_t n)
{
    size_t result = 0;

    while (n > 0) {
        result *= 10;
        result += n % 10;
        n /= 10;
    }
    return result;
}

size_t vga_printn(int n, struct vga_print_info info)
{
    size_t index = info.cursor.y * VGA_WIDTH + info.cursor.x;
    size_t len = 0;
    vga_entry_t *entry = NULL;

    if (n < 0) {
        vga_printc('-', info);
        n = -n;
        index++;
    }
    n = invert_number(n);
    while (n > 0) {
        entry = &vga_buffer[index++];
        entry->character = (n % 10) + '0';
        entry->color = info.color;
        len++;
        n /= 10;
    }
    return len;
}

static size_t strlen(const char *str)
{
    size_t len = 0;

    while (str[len])
        len++;
    return len;
}

static void reverse_string(char *str)
{
    size_t len = strlen(str);
    char tmp;

    for (size_t i = 0; i < len / 2; i++) {
        tmp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = tmp;
    }
}

size_t vga_printx(size_t n, struct vga_print_info info)
{
    char buffer[16] = { 0 };
    size_t buffer_index = 0;

    vga_prints("0x", info);
    info.cursor.x += 2;
    while (n > 0) {
        if (n % 16 < 10)
            buffer[buffer_index++] = (n % 16) + '0';
        else
            buffer[buffer_index++] = (n % 16) - 10 + 'A';
        n /= 16;
    }
    reverse_string(buffer);
    return vga_prints(buffer, info);
}

size_t vga_printb(size_t n, struct vga_print_info info)
{
    char buffer[32] = { 0 };
    size_t buffer_index = 0;

    vga_prints("0b", info);
    info.cursor.x += 2;
    while (n > 0) {
        buffer[buffer_index++] = (n % 2) + '0';
        n /= 2;
    }
    reverse_string(buffer);
    return vga_prints(buffer, info);
}

size_t vga_printp(void *p, struct vga_print_info info)
{
    return vga_printx((size_t)p, info);
}

size_t vga_printf(const char *format, struct vga_print_info info, ...)
{
    va_list args;
    size_t len = 0, old_x_index = 0;

    va_start(args, info);
    for (size_t i = 0; format[i]; i++) {
        old_x_index = info.cursor.x;
        if (format[i] == '%') {
            i++;
            switch (format[i]) {
            case 'c':
                info.cursor.x += vga_printc(va_arg(args, int), info);
                break;
            case 's':
                info.cursor.x += vga_prints(va_arg(args, char *), info);
                break;
            case 'd':
                info.cursor.x += vga_printn(va_arg(args, int), info);
                break;
            case 'x':
                info.cursor.x += vga_printx(va_arg(args, size_t), info);
                break;
            case 'p':
                info.cursor.x += vga_printp(va_arg(args, void *), info);
                break;
            case 'b':
                info.cursor.x += vga_printb(va_arg(args, size_t), info);
                break;
            default:
                info.cursor.x += vga_printc(format[i], info);
                break;
            }
        } else {
            info.cursor.x += vga_printc(format[i], info);
        }
        len += info.cursor.x - old_x_index;
        check_newline(&info);
    }
    va_end(args);
    return len;
}