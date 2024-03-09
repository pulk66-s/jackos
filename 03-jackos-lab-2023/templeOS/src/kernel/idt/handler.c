#include <idt.h>
#include <pic.h>
#include <display/vga.h>

static handler_t handlers[IDT_SIZE] = {0};

void isr_handler(registers_t *regs)
{
    if (handlers[regs->interrupt]) {
        handlers[regs->interrupt](regs);
    }
}

void irq_handler(registers_t *regs)
{
    if (regs->interrupt >= 40) {
        pic_write(0xa0, 0x20);
    }
    pic_write(0x20, 0x20);
    if (handlers[regs->interrupt]) {
        handlers[regs->interrupt](regs);
    }
}

void set_idt_callback(uint8_t index, handler_t call)
{
    handlers[index] = call;
}
