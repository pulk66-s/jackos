# Introduction to JackOS Minix version

## Introduction <a name="introduction">

A two-stage BIOS bootloader (16-bit boot sector, A20, switch to protected mode, C stage that loads the ELF kernel from disk) and a 32-bit C kernel with IDT/PIC, PS/2 keyboard, TTY and a physical page allocator. Requires an `i686-elf` cross-compiler (path set in `mk/config.mk`) and QEMU.

## Table of contents <a name="table-of-contents"></a>

- [Introduction](#introduction)
- [Table of contents](#table-of-contents)
- [How to run it](#how-to-run-it)
  - [Build](#build)
  - [Run](#run)
  - [Clean](#clean)
- [How to contrib](#how-to-contrib)
- [Code explanation](#code-explanation)

## How to run it <a name="how-to-run-it"></a>

### Build <a name="build"></a>

```bash
make
```

### Run <a name="run"></a>

```bash
make run
```

### Clean <a name="clean"></a>

```bash
make clean
```

## How to contrib <a name="how-to-contrib"></a>

See [CONTRIB.md](doc/CONTRIB.md)

## Code explanation <a name="code-explanation"></a>

See [CODE.md](doc/CODE.md)
