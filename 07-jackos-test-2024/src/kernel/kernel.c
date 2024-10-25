#include "drivers/vga.h"
#include "interrupts/idt.h"
#include "interrupts/isr.h"
#include "interrupts/timer.h"
#include "drivers/ps2/keyboard.h"

void kmain()
{
    // Default table entries
    isr_init();
    idt_init();

    // Set interrupt flag
    __asm__("sti");

    init_timer(50);
    init_keyboard();
    for (;;);
}
