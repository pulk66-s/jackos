#include "keyboard.h"

#include "interrupts/idt.h"
#include "interrupts/isr.h"
#include "interrupts/port.h"
#include "drivers/vga.h"

static enum keyboard_layout current_layout = FR;

static char layouts[LAYOUTS_NUM][KEYS_NUM] = {
    #include "layouts/fr.txt"
    #include "layouts/us.txt"
};

static uint8_t resolve_scancode(uint8_t scancode)
{
    if (scancode >= KEYS_NUM) {
        return 0;
    }

    return layouts[current_layout][scancode];
}

static void callback(registers_t *regs)
{
    uint8_t scancode = port_byte_in(0x60);
    uint8_t pressed_char = resolve_scancode(scancode);

    // Ignore key releases (bit 7 set) and keys without a character
    if (!pressed_char)
        return;
    // TODO
    vga_putc(20, 20, pressed_char, VGA_BLACK, VGA_WHITE);
}

void init_keyboard()
{
    isr_register_handler(33, callback);
}

void set_layout(enum keyboard_layout layout)
{
    current_layout = layout;
}

enum keyboard_layout get_layout()
{
    return current_layout;
}
