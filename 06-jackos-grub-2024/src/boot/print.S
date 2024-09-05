# Print a string in teletype (real mode only)
# Arg: bx -> The string to print
print_string:
  mov $0x0E, %ah
1:
  cmp $0, (%bx)
  je 2f
  mov (%bx), %al
  int $0x10
  inc %bx
  jmp 1b
2:
  ret

# Print a char in teletype (real mode only)
# Arg: al -> The char to print
print_char_16:
  mov $0x0E, %ah
  mov $0x7, %bl
  int $0x10
  ret
