# JackOS lab (2023-2024)

A workspace of several independent attempts at JackOS, written between
June 2023 and March 2024. Each subfolder is a separate kernel with its own Makefile.

| Folder | Period | What it is |
|---|---|---|
| [cpp](cpp) | Jun-Jul 2023 | C++ kernel booted by GRUB (Multiboot): VGA class, GDT, IDT, PIC, keyboard, heap, heap-backed `String`/`Array` types |
| [mitc](mitc) | Aug 2023 | C kernel following MIT 6.828 (JOS): own boot sector loading an ELF kernel, early page directory, CGA and serial console, kernel monitor with `help`/`nvram` commands |
| [minixC](minixC) | Sep-Oct 2023 | Two-stage BIOS bootloader (A20, protected mode, ELF kernel loading from disk), IDT/PIC, PS/2 keyboard, TTY, physical page allocator; documented in [minixC/doc](minixC/doc/code) |
| [cp_minixc](cp_minixc) | Mar 2024 | Snapshot copy of `minixC` taken before the next rewrite |
| [templeOS](templeOS) | Mar 2024 | NASM boot sector with a FAT32 BPB, ATA PIO read/write, heap, IDT, keyboard queue, FAT32 driver and a TTY with `ls`/`clear` (the name is a nod to TempleOS; there is no HolyC) |
| [dep_viewer](dep_viewer) | Sep 2023 | Python tool that reads GCC `.d` dependency files and renders an interactive include graph (pyvis/vis-network) |

## Build and run

All kernels need an `i686-elf` GCC cross-compiler (`i686-elf-g++` for `cpp`),
plus NASM or GNU as, and QEMU. Several `config.mk` files expect the toolchain in
`~/cc/bin`; edit that path or override `CC`/`AS`/`LD`. See each subfolder's README.

## Status

Exploration. Each attempt was dropped for the next one once its main goal (C++ in
the kernel, paging, an ELF bootloader, FAT32) was reached or stalled.
