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

Requires `i686-elf-gcc`, `i686-elf-ld` (prefix set by `CROSS`), NASM, coreutils
`truncate` and QEMU.

```sh
make            # builds myos.img: boot sector + kernel, padded to 16 MiB
make run        # qemu-system-i386 -drive format=raw,file=myos.img
make run_qemu   # same, with -d int -no-reboot (logs every interrupt)
make fclean
```

`QEMU_EXTRA` adds QEMU options. The image is a raw hard-disk image. It used to be
named `myos.iso`, and booting it as a CD (`-cdrom`) gives SeaBIOS's
"Boot failed: could not read the boot disk"; as a hard disk it boots. The boot
sector reads 31 sectors, so `kernel.bin` must stay under 15.5 KiB.

## Status

Experiment. Boots to protected mode, prints a status line on the first row, and
echoes the last key pressed at a fixed position (column 20, row 20), using the FR
layout by default; there is no shell. Fixed after the fact: key releases overwrote
the echoed character with a blank, the layout lookup read one entry past the
table, the kernel entry stub was linked last instead of at `0x1000`, and the linker
page-aligned `.rodata` so that the kernel no longer fit in the 31 sectors read by
the boot sector (now linked with `-N`).

## Acknowledgements

The boot sector, port helpers and timer setup follow the structure of
[cfenollosa/os-tutorial](https://github.com/cfenollosa/os-tutorial).
