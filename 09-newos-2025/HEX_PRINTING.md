# OS Project - Hex Printing Functions

This operating system project includes comprehensive hexadecimal printing capabilities for both 16-bit and 32-bit modes.

## Features

### 16-bit Mode Hex Printing (Assembly)

Located in `src/boot/entry.asm`:

#### `print_hex16`
- **Purpose**: Print a 16-bit value in hexadecimal format
- **Input**: DX register contains the 16-bit value to print
- **Output**: Prints "0x" followed by 4 hex digits (e.g., "0x7C00")
- **Usage Example**:
  ```asm
  mov dx, 0x1234
  call print_hex16    ; Prints "0x1234"
  ```

#### `print_hex8`
- **Purpose**: Print an 8-bit value in hexadecimal format  
- **Input**: DL register contains the 8-bit value to print
- **Output**: Prints "0x" followed by 2 hex digits (e.g., "0xAB")
- **Usage Example**:
  ```asm
  mov dl, 0xAB
  call print_hex8     ; Prints "0xAB"
  ```

### 32-bit Mode Hex Printing (C)

Located in `src/boot/boot32.c`:

#### `print_hex32_at_pos`
- **Purpose**: Print a 32-bit value in hexadecimal format at a specific screen position
- **Input**: 
  - `unsigned int value`: The 32-bit value to print
  - `int row`: Screen row (0-24)
  - `int col`: Screen column (0-79)
- **Output**: Prints "0x" followed by 8 hex digits at the specified position
- **Usage Example**:
  ```c
  print_hex32_at_pos(0x12345678, 5, 10);  // Prints "0x12345678" at row 5, col 10
  ```

#### `print_string_at_pos`
- **Purpose**: Print a string at a specific screen position with color attributes
- **Input**:
  - `const char* str`: String to print
  - `int row`: Screen row (0-24)  
  - `int col`: Screen column (0-79)
  - `unsigned char attr`: Color attribute (e.g., 0x0F for white on black)

## Demonstration

The bootloader demonstrates the hex printing functions by showing:
1. Current code segment and instruction pointer (CS:IP)
2. Current stack pointer value
3. Test values (0x1234 and 0xAB)

When the system switches to 32-bit mode and loads the C code, it displays:
1. Video memory address (0xB8000)
2. Code location address  
3. Current stack pointer value

## Building and Running

```bash
make clean && make run
```

This will build the OS and run it in QEMU, where you can see the hex printing functions in action.

## Technical Notes

- The 16-bit functions use BIOS interrupts (int 0x10) for display
- The 32-bit functions write directly to VGA text mode memory (0xB8000)
- All functions preserve registers and can be safely called from other code
- The hex digits A-F are displayed in uppercase
- Color coding: 16-bit mode uses default white text, 32-bit mode uses bright green for hex values
