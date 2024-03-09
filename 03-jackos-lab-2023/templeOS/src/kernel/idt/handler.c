#include <idt.h>
#include <pic.h>
#include <display/vga.h>

static handler_t handlers[IDT_SIZE] = {0};

void isr_handler(registers_t *regs)
{
    // if (regs->interrupt != 13) {
    vga_printf("Interrupt: %d\n", (struct vga_print_info) {
        .color = { .bg = VGA_COLOR_RED, .fg = VGA_COLOR_WHITE },
        .cursor = { .x = 0, .y = 23 }
    }, regs->interrupt);
    // }
    if (handlers[regs->interrupt]) {
        handlers[regs->interrupt](regs);
    }
}

void irq_handler(registers_t *regs)
{
    // vga_printf("Interrupt: %d\n", (struct vga_print_info) {
    //     .color = { .bg = VGA_COLOR_RED, .fg = VGA_COLOR_WHITE },
    //     .cursor = { .x = 0, .y = 23 }
    // }, regs->interrupt);
    if (regs->interrupt >= 40) {
        outb(0xa0, 0x20);
    }
    outb(0x20, 0x20);
    if (handlers[regs->interrupt]) {
        handlers[regs->interrupt](regs);
    }
}

void set_idt_callback(uint8_t index, handler_t call)
{
    handlers[index] = call;
}
