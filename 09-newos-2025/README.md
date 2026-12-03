# newos (2025)

A two-stage BIOS bootloader experiment from September 2025.

## Features

- Stage 1 (`src/boot/entry.asm`, NASM, 16-bit): A20 enable with fast-A20
  (port `0x92`) and 8042 keyboard-controller fallback, plus an A20 check; loads
  stage 2 with BIOS `int 0x13`; hex printing helpers; switch to 32-bit protected mode
- Stage 2 (`src/boot/boot32.c`, C, 32-bit): ATA PIO sector reads, reads the first kernel
  sector, dumps it to the VGA text buffer and checks the ELF magic
- Kernel (`src/kernel`): a C entry that prints a message in protected mode; stage 2
  does not load or jump to it yet

Disk layout: sector 0 = stage 1, sectors 1-4 = stage 2, from sector 5 = kernel ELF.
[HEX_PRINTING.md](HEX_PRINTING.md) documents the debug printing helpers.

## Build and run

Requires `nasm`, `gcc` with `-m32` support, GNU `ld`/`objcopy`, and QEMU (the run
target uses KVM).

```sh
make        # build/os.img (16 MiB)
make run    # qemu-system-i386 -m 2G -hda build/os.img -boot c -enable-kvm
```

## Status

Experiment (two commits), stopped before the kernel is actually loaded.
