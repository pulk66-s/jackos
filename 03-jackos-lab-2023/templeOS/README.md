# JackOS "templeOS" variant

A 32-bit C kernel written in March 2024, focused on disks and FAT32. The name is a
nod to TempleOS; the code is plain C and NASM.

## Features

- NASM boot sector carrying a FAT32 BIOS Parameter Block; switches to protected
  mode and loads the kernel to `0x100000` with ATA PIO
- GDT, IDT with interrupt handlers, PS/2 keyboard driver feeding a key queue
- Kernel heap with `malloc`/`free`
- ATA PIO LBA read and write, wrapped in a generic disk driver interface
- FAT32: header parsing and checks, FAT table, root directory setup with `.` and `..` entries
- VGA text output and a TTY with a command table (`ls`, `clear`)
- `make test` builds the kernel with the files in `tests/` (VGA, print, FAT checks)

## Build and run

Requires an `i686-elf` GCC cross-compiler and binutils (prefix `CROSS`, default
`i686-elf-` from `PATH`), NASM and QEMU.

```sh
make        # bin/os.bin = boot sector + kernel + 1 GiB zero padding (the FAT32 volume)
make run    # builds, then: qemu-system-x86_64 -boot order=c -drive format=raw,file=bin/os.bin
make test   # same image, built with the test kernel
make fclean # removes objects, listings and binaries
```

The image is 1 GiB of real zeros, so each build writes 1 GiB to disk. The Makefile
writes an `objdump -S` listing next to every source file (`*.c.asm`, `*.asm.asm`);
they are build outputs and are not kept in the repository.

## Status

Experiment, last worked on in March 2024 (FAT32 directory handling in progress).
Builds with a current GCC and boots in QEMU to a `$>` prompt after a few seconds of
FAT32 setup; `ls` lists the root directory (`.` and `..`), `clear` works, other input
answers `Command not found`.

## Acknowledgements

The boot sector layout, kernel entry and compiler flags reuse the PeachOS base
already used in [02-jackos-v2-2022](../../02-jackos-v2-2022).
