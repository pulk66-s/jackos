#include <drivers/keyboard.h>
#include <idt.h>
#include <pic.h>

void keyboard_handler(registers_t *regs)
{
    uint8_t scancode = inb(KEYBOARD_DATA_PORT);
    char c = keyboard_driver_evaluate_scancode(scancode);

    if (c != 0) {
        keyboard_drive_pass_char(c);
    }
}

void init_keyboard_driver(void)
{
    set_idt_callback(KEYBOARD_IRQ, keyboard_handler);
}
