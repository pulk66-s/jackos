# JackOS test kernel (2024)

A compact rebuild of the classic BIOS boot sector + C kernel pipeline, written over
three days in October 2024 to get interrupts and keyboard input working quickly.

## Features

- NASM boot sector: stack setup, BIOS `int 0x13` disk read of the kernel to
  `0x1000`, GDT, switch to 32-bit protected mode
- Kernel linked as a flat binary at `0x1000` (`-Ttext 0x1000 --oformat binary`)
- IDT with ISR/IRQ stubs in NASM, PIC remap, port I/O helpers
- PIT timer at 50 Hz
- PS/2 keyboard driver with AZERTY (FR) and QWERTY (US) scancode tables
- VGA text `putc`/`puts`

## Build and run

Requires `i686-elf-gcc`, `i686-elf-ld`, NASM and QEMU.

```sh
make            # builds myos.iso (raw disk image: boot sector + kernel + 16 MiB padding)
make run_qemu   # qemu-system-x86_64 -d int -no-reboot myos.iso
```

## Status

Experiment. Keystrokes are echoed at a fixed screen position; there is no shell.

## Acknowledgements

The boot sector, port helpers and timer setup follow the structure of
[cfenollosa/os-tutorial](https://github.com/cfenollosa/os-tutorial).
