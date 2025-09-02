/* boot32.ld - Linker script for second sector boot code */
ENTRY(_start)

SECTIONS
{
    . = 0x50000;
    
    .text : {
        *(.text.start)
        *(.text*)
    }
    
    .data : {
        *(.data*)
    }
    
    .rodata : {
        *(.rodata*)
    }
    
    .bss : {
        *(.bss*)
    }
}
