# MIT C Jackos

## Introduction

This project is a C version of Jackos built while following the MIT 6.828 course (JOS): a boot sector that loads an ELF kernel, an early page directory mapping the kernel high, CGA and serial consoles, and a small kernel monitor (`help`, `nvram`). Parts of the boot and paging code follow the JOS lab sources.

## Documentation

There is no separate documentation folder for this variant; the code is commented inline.

## Installation

This project is built in `C` and `GAS` with `make`. It needs an `i686-elf` cross
compiler and binutils (see [here](https://wiki.osdev.org/GCC_Cross-Compiler)),
Python 3 (to sign the boot sector) and QEMU. The toolchain prefix is `CROSS`
(default `i686-elf-`, taken from `PATH`): `make CROSS=/opt/cross/bin/i686-elf-`.

## How to use

### Build

```sh
make
```

It produces `bin/MITJackos.img`, a raw disk image: boot sector in sector 0, kernel ELF from sector 1.
Objects, listings (`*.asm`) and the kernel ELF go to `obj/`.

### Run

```sh
make run      # same as make qemu
```

It builds, then runs `qemu-system-i386 -serial mon:stdio -drive format=raw,file=bin/MITJackos.img`.
The kernel monitor (`KJOS>`) reads its input from the serial port, so type the
commands in the terminal (`help`, `nvram`); the VGA window mirrors the output.
Press `Ctrl-A X` to quit QEMU.

### Other

- `make clean` / `make fclean` remove `obj/` and `bin/`.
- `make re` rebuilds everything.

## Status

Stopped in August 2023, after the physical page allocator and the first kernel page
directory. Builds with a current GCC and boots in QEMU to the kernel monitor.

Fixed when the project was brought back to life:

- the kernel link rule passed the output file as an extra input (`-b binary $(KERNEL_BIN)`)
- the boot loader rounded the end address of each segment down to a sector boundary
  instead of rounding the start address, so segments not starting on a sector were
  loaded at the wrong place and the last partial sector was dropped
- recent GCC no longer emits stabs, so `.stab` became a separate writable segment whose
  physical address was its `0xF01xxxxx` virtual address; every section in
  `kernel.ld` now has an `AT()` load address
- `mem_init` built page tables with pages taken from the top of RAM, outside the 4 MiB
  mapped by `entry_pgdir`; `check_page_free_list(1)` (which moves low pages to the front
  of the free list, as in JOS) is called again
- `libclib/Makefrag` was included twice
