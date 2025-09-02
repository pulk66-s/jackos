ENTRY(_start)

SECTIONS
{
  . = 0x00005000;   /* Adresse où Stage 1 le charge */

  .text : {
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
