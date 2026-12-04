# Start the CPU: switch to 32-bit protected mode, jump into C.
# The BIOS loads this code from the first sector of the hard disk into
# memory at physical address 0x7c00 and starts executing in real mode
# with %cs=0 %ip=7c00.

.globl start
start:
  .code16 # Assemble for 16-bit mode
  cli     # Disable interrupts
  cld     # String operations increment

  # Set up the important data segment registers (DS, ES, SS).
  xor %ax, %ax  # Segment number zero
  mov %ax, %ds  # -> Data Segment
  mov %ax, %es  # -> Extra Segment
  mov %ax, %ss  # -> Stack Segment

  mov $0x7c00, %bp
  mov %bp, %sp
  
  mov $0x02, %al
  xor %bx, %bx
  mov %bx, %es
  mov $0x7e00, %bx
  call read_disk
  jmp switch_32

#include "disk.S"
#include "print.S"

. = 510
.byte 0x55
.byte 0xaa

#include "switch_32.S"
