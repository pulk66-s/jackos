#include "kernel.h"

// Kernel entry point - this is what the bootloader jumps to
void _start(void) __attribute__((section(".text.entry")));

void kmain(struct kernel_info *kinfo)
{
    // Kernel main function
    // TODO: Initialize kernel subsystems
    (void)kinfo; // Suppress unused parameter warning
    
    // Halt the CPU
    while(1) {
        __asm__ volatile("hlt");
    }
}

void _start(void)
{
    // Early kernel initialization
    struct kernel_info kinfo = {0};
    
    // Call kernel main
    kmain(&kinfo);
    
    // Should never return, but halt just in case
    while(1) {
        __asm__ volatile("hlt");
    }
}
