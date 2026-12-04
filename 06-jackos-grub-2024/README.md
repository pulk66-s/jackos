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
- A `bochsrc` for debugging with Bochs

## Build and run

Requires an `i686-elf` cross toolchain (`CROSS` in `mk/config.mk`; `make CROSS=`
uses the host `gcc`/`ld`, which already get `-m32`/`-m elf_i386`), Python 3, and
QEMU or Bochs.

```sh
make            # builds bin/jos.iso (raw disk image, not an ISO 9660 file)
make run        # qemu-system-i386 -drive format=raw,file=./bin/jos.iso
make run_bochs  # bochs -q, using ./bochsrc
make fclean     # removes bin/
```

`QEMU_EXTRA` adds QEMU options, for example `make run QEMU_EXTRA="-s -S"` to wait
for GDB. Because the file is not an ISO, booting it with `-cdrom` fails.

Image layout: sector 0 is the boot sector, sector 1 holds the GDT, the 32-bit code
and the C stage (`bin/boot.bin` is 2 sectors), then the kernel ELF (`bin/kernel.bin`)
padded to whole sectors. The boot sector reads 2 sectors to `0x7e00`.

## Status

Boots to protected mode and stops there, as written: the BIOS screen stays as is
(nothing is printed after `Booting from Hard Disk...`) and the CPU spins in
`read_kernel()` in `boot.c` (QEMU `info registers`: `CR0=00000011`, EIP inside
`read_kernel`). The kernel loading step was never written, and `kernel/main.c` is
an empty loop. Fixed after the fact: the stack setup loaded `%bp` from memory
(`mov 0x7c00, %bp`) instead of the constant `$0x7c00`, and the unused
`cleaning()` helper looped `VGA_HEIGHT * VGA_BUFFER` times.

## Acknowledgements

The boot sector comments and layout follow xv6's `bootasm.S`.
