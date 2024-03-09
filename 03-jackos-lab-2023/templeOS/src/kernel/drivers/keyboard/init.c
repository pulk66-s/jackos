#include <drivers/keyboard.h>
#include <idt.h>
#include <pic.h>
#include <display/vga.h>

void keyboard_handler(registers_t *regs)
{
    vga_printf("Keyboard interrupt\n", (struct vga_print_info) {
        .color = { .bg = VGA_COLOR_BLACK, .fg = VGA_COLOR_CYAN },
        .cursor = { .x = 0, .y = 12 }
    });
}

void init_keyboard_driver(void)
{
    set_idt_callback(KEYBOARD_IRQ, keyboard_handler);
}
