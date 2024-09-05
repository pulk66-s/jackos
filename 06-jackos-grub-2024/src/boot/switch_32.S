switch_32:
  lgdt gdtr
  mov %cr0, %eax
  or $0b1, %al
  mov %eax, %cr0
  ljmp $0x8, $code_32

gdt_start:
gdt_null:
  .word 0, 0
  .byte 0, 0, 0, 0
gdt_code:
  .word 0xffff, 0
  .byte 0, 0x9a, 0xcf, 0
gdt_data:
  .word 0xffff, 0
  .byte 0, 0x92, 0xcf, 0
gdt_end:
gdtr:
  .word gdt_end - gdt_start - 1
  .long gdt_start

.code32
code_32:
  movw $0x10, %ax # Our data segment selector
  movw %ax, %ds   # -> DS: Data Segment
  movw %ax, %es   # -> ES: Extra Segment
  movw %ax, %fs   # -> FS
  movw %ax, %gs   # -> GS
  movw %ax, %ss   # -> SS: Stack Segment
  movl $start, %esp
  call read_kernel

spin:
  jmp spin
