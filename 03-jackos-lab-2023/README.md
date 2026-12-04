# JackOS lab (2023-2024)

A workspace of several independent attempts at JackOS, written between
June 2023 and March 2024. Each subfolder is a separate kernel with its own Makefile.

| Folder | Period | What it is |
|---|---|---|
| [cpp](cpp) | Jun-Jul 2023 | C++ kernel booted by GRUB (Multiboot): VGA class, GDT, IDT, PIC, keyboard, heap, heap-backed `String`/`Array` types |
| [mitc](mitc) | Aug 2023 | C kernel following MIT 6.828 (JOS): own boot sector loading an ELF kernel, early page directory, CGA and serial console, kernel monitor with `help`/`nvram` commands |
| [minixC](minixC) | Sep-Oct 2023 | Two-stage BIOS bootloader (A20, protected mode, ELF kernel loading from disk), IDT/PIC, PS/2 keyboard, TTY, physical page allocator; documented in [minixC/doc](minixC/doc/code) |
| [templeOS](templeOS) | Mar 2024 | NASM boot sector with a FAT32 BPB, ATA PIO read/write, heap, IDT, keyboard queue, FAT32 driver and a TTY with `ls`/`clear` (the name is a nod to TempleOS; there is no HolyC) |
| [dep_viewer](dep_viewer) | Sep 2023 | Python tool that reads GCC `.d` dependency files and renders an interactive include graph (pyvis/vis-network) |

## Build and run

The kernels need an `i686-elf` GCC cross-compiler and binutils (`i686-elf-g++` for
`cpp`), NASM or GNU as, Python 3 (`mitc`, `minixC`), `grub-mkrescue`/`grub-file` with
xorriso (`cpp`) and QEMU. Every Makefile takes the toolchain prefix from `CROSS`
(default `i686-elf-`, found in `PATH`), so `make CROSS=/opt/cross/bin/i686-elf-` works too.

| Folder | `make` produces | `make run` / QEMU command | What works |
|---|---|---|---|
| cpp | `bin/JackOS.iso` | `make run`: `qemu-system-i386 ... -drive format=raw,media=cdrom,file=bin/JackOS.iso -serial stdio` | boot messages, keyboard scancodes |
| mitc | `bin/MITJackos.img` | `make run`: `qemu-system-i386 -serial mon:stdio -drive format=raw,file=bin/MITJackos.img` | kernel monitor on the serial port (`help`, `nvram`) |
| minixC | `bin/MJackOS.img` | `make run`: `qemu-system-i386 -drive format=raw,file=bin/MJackOS.img` | `$>` prompt with keyboard echo, no commands yet |
| templeOS | `bin/os.bin` (1 GiB) | `make run`: `qemu-system-x86_64 -boot order=c -drive format=raw,file=bin/os.bin` | `$>` prompt, `ls` (FAT32 root: `.` `..`), `clear` |

`dep_viewer` is a Python script, not a kernel.

## Status

Exploration. Each attempt was dropped for the next one once its main goal (C++ in
the kernel, paging, an ELF bootloader, FAT32) was reached or stalled. All four kernels
build with a current GCC and boot in QEMU; see each subfolder's README for details.
