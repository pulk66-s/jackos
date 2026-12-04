ENTRY(_start)

KERNEL_VMA = 0xFFFFFFFF80000000;
KERNEL_LMA = 0x00100000;

SECTIONS
{
  . = KERNEL_VMA;

  .text : AT(KERNEL_LMA) { *(.text.entry) *(.text*) }
  .rodata : AT(ADDR(.rodata) - KERNEL_VMA + KERNEL_LMA) { *(.rodata*) }
  .data : AT(ADDR(.data) - KERNEL_VMA + KERNEL_LMA) { *(.data*) }
  .bss  : AT(ADDR(.bss)  - KERNEL_VMA + KERNEL_LMA) { *(COMMON) *(.bss*) }

  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
