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

Requires an `i686-elf` GCC cross-compiler and binutils, NASM and QEMU.

```sh
make            # bin/os.bin = boot sector + kernel + 16 MiB padding (raw disk image)
make run        # builds, then: qemu-system-i386 -drive format=raw,file=bin/os.bin
make fclean     # removes objects and binaries
make CROSS=/path/to/i686-elf-   # toolchain prefix (default: i686-elf- from PATH)
```

The boot sector reads 100 sectors (50 KiB) for the kernel; the kernel is about 16 KiB.

## Status

Experiment, stopped once the heap and file system worked. Builds with a current GCC
and boots in QEMU: the kernel clears the screen, prints one formatted test line and
halts (there is no keyboard handling, by design at this stage).

## Acknowledgements

The boot sector, kernel entry and compiler flags are adapted from PeachOS, the
kernel built in Daniel McCarthy's course "Developing a Multithreaded Kernel From
Scratch" (the boot sector still carries the `PEACHOS BOO` volume label). The heap,
file system and libraries were written on top of that base.
