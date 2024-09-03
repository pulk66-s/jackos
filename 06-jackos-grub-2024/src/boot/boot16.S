.globl start
start:
  .code16
  mov $0x0E, %ah
  mov $'X', %al
  mov $0x00, %bh
  mov $0x07, %bl
	int $0x10

loop:
	jmp loop

. = 510
.byte 0x55
.byte 0xaa
