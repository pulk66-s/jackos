# JackOS v2 (2022)

A rewrite of JackOS, done over two weeks in September/October 2022, without
GRUB: a custom BIOS boot sector loads the kernel itself.

## Features

- 512-byte NASM boot sector with a FAT16 BIOS Parameter Block; switches to
  32-bit protected mode and reads the kernel to `0x100000` with ATA PIO (LBA, ports `0x1F2-0x1F7`)
- Kernel entry in assembly: segment setup, A20 enable via port `0x92`, master PIC remap
- GDT built and loaded from C (`src/gdt`)
- Block-based kernel heap: 4 KiB blocks tracked in an entry table at `0x01000000`, with `malloc`/`free`
- In-memory hierarchical file system (create, read, write, move, info) built on the heap
- VGA text output with a small `printf`, `panic`, and string/memory helpers

There is no IDT or keyboard yet: the kernel prints a message and halts.

## Build and run

Requires an `i686-elf` GCC cross-compiler, NASM and QEMU. The Makefile hardcodes
a local cross-compiler path in `CC`/`LD`, so override them:

```sh
make CC=i686-elf-gcc LD=i686-elf-ld        # bin/os.bin = boot sector + kernel + 16 MiB padding
make qemu CC=i686-elf-gcc LD=i686-elf-ld   # boots it in qemu-system-i386
```

## Status

Experiment, stopped once the heap and file system worked.

## Acknowledgements

The boot sector, kernel entry and compiler flags are adapted from PeachOS, the
kernel built in Daniel McCarthy's course "Developing a Multithreaded Kernel From
Scratch" (the boot sector still carries the `PEACHOS BOO` volume label). The heap,
file system and libraries were written on top of that base.
