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
  mov %ax, %cx  # -> Code Segment

  mov 0x9000, %bp
  mov %bp, %sp

  mov $hello_message, %bx
  call print_string

spin:
  jmp spin

# Print a string in teletype (real mode only)
# Arg: bx -> The string to print
print_string:
  mov $0x0E, %ah
print_string_1:
  cmp $0, (%bx)
  je print_string_2
  mov (%bx), %al
  int $0x10
  inc %bx
  jmp print_string_1
print_string_2:
  ret

# Print a char in teletype (real mode only)
# Arg: al -> The char to print
print_char:
  mov $0x0E, %ah
  mov $0x7, %bl
  int $0x10
  ret

hello_message:
  .ascii "Jack Operating System Boot"

. = 510
.byte 0x55
.byte 0xaa
