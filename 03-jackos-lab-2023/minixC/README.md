# Introduction to JackOS Minix version

## Introduction <a name="introduction">

A two-stage BIOS bootloader (16-bit boot sector, A20, switch to protected mode, C stage that loads the ELF kernel from disk) and a 32-bit C kernel with IDT/PIC, PS/2 keyboard, TTY and a physical page allocator. Requires an `i686-elf` cross-compiler and binutils (prefix `CROSS` in `mk/config.mk`, default `i686-elf-` from `PATH`), Python 3 and QEMU.

## Table of contents <a name="table-of-contents"></a>

- [Introduction](#introduction)
- [Table of contents](#table-of-contents)
- [How to run it](#how-to-run-it)
  - [Build](#build)
  - [Run](#run)
  - [Clean](#clean)
- [Status](#status)
- [How to contrib](#how-to-contrib)
- [Code explanation](#code-explanation)

## How to run it <a name="how-to-run-it"></a>

### Build <a name="build"></a>

```bash
make
```

It produces `bin/MJackOS.img`, a raw disk image: the boot loader (boot sector plus the
second stage, 7 sectors in total) followed by the kernel ELF from sector 7
(`KERNEL_BASE_SECTOR` in `include/iso.h`). If the boot loader grows past 7 sectors,
that constant and the sector count read by `src/boot/read_sector.S` must change too.

### Run <a name="run"></a>

```bash
make run
```

It builds, then runs `qemu-system-i386 -drive format=raw,file=bin/MJackOS.img`.
`make run_debug` adds `-s -S` to wait for GDB.

### Clean <a name="clean"></a>

```bash
make clean
```

## Status <a name="status"></a>

Stopped in October 2023. Builds with a current GCC and boots in QEMU: the boot loader
loads the kernel ELF, which shows a `$>` prompt with keyboard input; the command table
is still empty, so every command answers `Unknown command`.

The image used to be named `.iso` although it is a raw disk, and the Makefile appended
to the previous image on every rebuild (so the kernel was no longer at the sector the
boot loader reads after a failed or repeated build); it is now recreated each time.

## How to contrib <a name="how-to-contrib"></a>

See [CONTRIB.md](doc/CONTRIB.md)

## Code explanation <a name="code-explanation"></a>

See [CODE.md](doc/CODE.md)
