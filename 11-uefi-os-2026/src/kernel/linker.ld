/* Linker script for the kernel */

ENTRY(_start)

SECTIONS
{
    /* Kernel will be loaded at 1MB */
    . = 0x100000;

    .text : ALIGN(4K)
    {
        *(.text.entry)  /* Entry point first */
        *(.text)
        *(.text.*)
    }

    .rodata : ALIGN(4K)
    {
        *(.rodata)
        *(.rodata.*)
    }

    .data : ALIGN(4K)
    {
        *(.data)
        *(.data.*)
    }

    .bss : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
        *(.bss.*)
    }

    /* Discard sections we don't need */
    /DISCARD/ :
    {
        *(.comment)
        *(.eh_frame)
        *(.note*)
    }
}
