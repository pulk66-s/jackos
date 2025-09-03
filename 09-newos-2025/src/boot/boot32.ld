ENTRY(_start)

SECTIONS
{
  . = 0x00005000;   /* Adresse où Stage 1 le charge */

  .text : {
    KEEP(*(.text.start))   /* forcer cette section à rester et être en premier */
    *(.text*)
    *(.rodata*)
  }

  .data : {
    *(.data*)
  }

  .bss : {
    __bss_start = .;
    *(.bss*) *(COMMON)
    __bss_end = .;
  }
}
