/* linker.ld */
ENTRY(_start)        /* point d’entrée = fonction _start */

SECTIONS
{
  /* L’adresse où ton kernel sera chargé */
  . = 0x00100000;

  .text : {
    *(.text*)        /* toutes les sections .text */
    *(.rodata*)      /* code + constantes */
  }

  .data : {
    *(.data*)        /* données initialisées */
  }

  .bss : {
    __bss_start = .;
    *(.bss*) *(COMMON)
    __bss_end = .;
  }
}
