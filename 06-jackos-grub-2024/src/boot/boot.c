#include "vga.h"
#include "types.h"

// VGA Buffer to print in protected mode
static uint8_t *vga = (uint8_t *)VGA_BUFFER;
static int vga_index = 0;
static uint8_t vga_color = 0x0F;

static void print_char(char c)
{
    vga[vga_index++] = c;
    vga[vga_index++] = vga_color;
}

static void print_string(const char *str)
{
    for (int i = 0; str[i]; i++)
        print_char(str[i]);
}

static void cleaning(void)
{
    uint16_t *vga_16 = (uint16_t *)vga;

    for (int i = 0; i < VGA_HEIGHT * VGA_BUFFER; i++) {
        vga_16[i] = 0;
    }
}

static void panic(const char *err)
{
    cleaning();
    vga_color = 0x0C;
    vga_index = 0;
    print_string(err);
    for (;;);
}

/**
 * Main function, this function read the kernel code and launch it
*/
void read_kernel()
{
    panic("test");
    for (;;);
}
