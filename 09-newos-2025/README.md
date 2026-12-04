# newos (2025)

A two-stage BIOS bootloader experiment from September 2025.

## Features

- Stage 1 (`src/boot/entry.asm`, NASM, 16-bit): A20 enable with fast-A20
  (port `0x92`) and 8042 keyboard-controller fallback, plus an A20 check; loads
  stage 2 with BIOS `int 0x13`; hex printing helpers; switch to 32-bit protected mode
- Stage 2 (`src/boot/boot32.c`, C, 32-bit, linked at `0x5000`): ATA PIO sector
  reads, reads the first kernel sector, dumps it to the VGA text buffer, checks the
  ELF magic, copies every `PT_LOAD` segment to its physical address (zeroing
  `.bss`) and jumps to `e_entry`
- Kernel (`src/kernel`, linked at `0x100000`): `kernel_entry.asm` calls `kmain`,
  which prints a message on row 10

Disk layout: sector 0 = stage 1, sectors 1-4 = stage 2, from sector 5 = kernel ELF.
[HEX_PRINTING.md](HEX_PRINTING.md) documents the debug printing helpers.

## Build and run

Requires `nasm`, an `i686-elf` toolchain (`CROSS`; `make CROSS=` uses the host
`gcc`/`ld`), GNU `objcopy`, and QEMU.

```sh
make        # build/os.img (16 MiB)
make run    # qemu-system-i386 -m 2G -drive format=raw,file=build/os.img -boot c
make clean  # removes build/
```

`QEMU_EXTRA` adds QEMU options, for example `make run QEMU_EXTRA=-enable-kvm`.
Stage 1 loads exactly 4 sectors of stage 2; the build fails if `boot32.bin` grows
past 2048 bytes.

## Status

Experiment (two commits). Boots through both stages: the screen shows the stage 2
log (`Hello from C in second sector!`, `Stage 1`-`Stage 4`, the ELF header bytes,
`Valid ELF file`, `Kernel loaded successfully!`) and then the kernel's
`Kernel is loaded in 32-bit Protected Mode!`. The original code stopped after the
ELF check. The segment loading and the jump were added afterwards, along with
two build fixes: the host compiler's `.eh_frame` and GOT made stage 2 larger
than the 4 sectors loaded by stage 1 (now built with `-fno-pie
-fno-asynchronous-unwind-tables`), and `kernel_entry.asm` was never assembled.
