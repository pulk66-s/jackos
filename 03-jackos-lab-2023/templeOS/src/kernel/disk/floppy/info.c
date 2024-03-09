#include <disk/floppy.h>
#include <display/vga.h>

static const char *drive_types[8] = {
    "none",
    "360kB 5.25\"",
    "1.2MB 5.25\"",
    "720kB 3.5\"",

    "1.44MB 3.5\"",
    "2.88MB 3.5\"",
    "unknown type",
    "unknown type"};

static struct vga_print_info default_print_info = {
    .color = {
        .bg = VGA_COLOR_BLUE,
        .fg = VGA_COLOR_WHITE},
    .cursor = {.x = 5, .y = 10}
};

static inline void outb(uint16_t port, uint8_t val)
{
    __asm__ volatile ( "outb %b0, %w1" : : "a"(val), "Nd"(port) : "memory");
    /* There's an outb %al, $imm8 encoding, for compile-time constant port numbers that fit in 8b. (N constraint).
     * Wider immediate constants would be truncated at assemble-time (e.g. "i" constraint).
     * The  outb  %al, %dx  encoding is the only option for all other cases.
     * %1 expands to %dx because  port  is a uint16_t.  %w1 could be used if we had the port number a wider C type */
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t ret;
    __asm__ volatile ( "inb %w1, %b0"
                   : "=a"(ret)
                   : "Nd"(port)
                   : "memory");
    return ret;
}

void floppy_detect_drives()
{
    outb(0x70, 0x10);

    unsigned drives = inb(0x71);

    vga_printf(" - Floppy drive 0: %s\n", default_print_info, drive_types[drives >> 4]);
    vga_printf(" - Floppy drive 1: %s\n", default_print_info, drive_types[drives & 0xf]);
}
