# JackOS bootloader restart (2024)

A fresh start on the boot path in September 2024, written in GNU assembler (AT&T
syntax) and C. Despite the folder name, GRUB is not used: the boot sector is hand-written.

## What is there

- 16-bit boot sector (`src/boot/boot_sector.S`): segment setup, BIOS `int 0x13`
  read of the next sectors to `0x7e00`, BIOS text printing, `0x55AA` signature
- Switch to 32-bit protected mode (`switch_32.S`) and a C stage (`boot.c`) with
  VGA text helpers and a `panic` routine
- `src/boot/sign.py` / `src/fill.py` helpers to pad and sign sectors
- Kernel (`src/kernel/main.c`) is still an empty loop; `inc/mmu.h` sketches the sector layout
- A `bochsrc` for debugging with Bochs (`josLog` and `logfile` are leftover Bochs logs)

## Build and run

Requires an `i686-elf` cross toolchain (configured in `mk/config.mk`), Python 3,
and Bochs or QEMU.

```sh
make            # builds bin/jos.iso (raw disk image, not a real ISO)
make run        # bochs -q, using ./bochsrc
make run_qemu   # qemu-system-i386 -s ./bin/jos.iso
```

## Status

Abandoned after reaching protected mode; the kernel loading step was never written.

## Acknowledgements

The boot sector comments and layout follow xv6's `bootasm.S`.
