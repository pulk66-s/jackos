# JackOS: hobby operating systems, from boot sector to UEFI (2022-2026)

Since 2022 I have restarted my hobby x86 operating system many times, each time
to learn a different layer: a GRUB-booted kernel with a GUI and shell, a
hand-written boot sector and heap, a C++ kernel, a kernel following MIT 6.828,
FAT32 on raw ATA, a toy language interpreter, a Rust attempt, and most recently a
UEFI bootloader that loads a 64-bit ELF kernel. This monorepo gathers the eleven
original repositories, with their full commit history, in chronological order.
Each generation stops at a different milestone; the tables below say what each one
actually does. Every generation builds with a single command and boots in QEMU, and CI
boots all of them and publishes a screenshot of each.

## Quick start

Only Docker is needed (the image provides the `i686-elf-*`/`x86_64-elf-*` toolchain, NASM,
GRUB, gnu-efi, OVMF and QEMU):

```bash
./jackos list            # generations
./jackos build all       # build everything in the jackos-dev image
./jackos run 01          # boot one generation in QEMU (host QEMU if installed)
./jackos test            # headless boot of every generation, screenshots in out/
```

Each folder also works on its own with `make` / `make run` / `make clean` if you have a
cross toolchain (`CROSS ?= i686-elf-` in every Makefile).

## Try it in a browser

The BIOS generations also boot in an x86 emulator ([v86](https://github.com/copy/v86)).
Build the page with `./jackos test && web/build.sh`, then host `web/dist` with any static web
server (`web/nginx.conf` is an example), or locally: `python3 -m http.server -d web/dist`.

## Timeline

| Folder | Period | Boot / arch | Language | Highlights | Commits |
|---|---|---|---|---|---|
| [01-jackos-2022](01-jackos-2022) | Mar-Sep 2022 | GRUB (Multiboot), i386 protected mode | C, NASM | GDT/IDT, PIC, PIT timer, PS/2 keyboard and mouse, VESA graphics via a BIOS32 real-mode trampoline, graphical TTY with `ls`/`cd`/`mkdir`/`cat`..., in-memory file tree. Team project | 41 |
| [02-jackos-v2-2022](02-jackos-v2-2022) | Sep-Oct 2022 | Own BIOS boot sector, ATA PIO kernel load, i386 protected mode | C, NASM | A20, PIC remap, block-table heap with `malloc`/`free`, in-memory hierarchical file system | 21 |
| [03-jackos-lab-2023](03-jackos-lab-2023) | Jun 2023-Mar 2024 | GRUB and own BIOS bootloaders, i386 | C++, C, NASM, GNU as, Python | Five variants: C++ kernel (GDT/IDT/keyboard/heap), MIT 6.828-style kernel (paging, serial console), two-stage bootloader loading an ELF kernel, FAT32 over ATA PIO with a TTY; plus a dependency-graph viewer | 75 |
| [04-rust-os-2024](04-rust-os-2024) | Mar 2024 | GRUB (Multiboot2), 32-bit stub | NASM, Rust (not yet linked) | Prints `OK` to VGA from the Multiboot2 entry; Rust part never started | 2 |
| [05-jos-c-2024](05-jos-c-2024) | Aug 2024 | none (Linux userland) | C | Interpreter for a C-like toy language: parser combinators, IR tree, functions, variables, REPL | 19 |
| [06-jackos-grub-2024](06-jackos-grub-2024) | Sep 2024 | Own BIOS boot sector, switch to protected mode | GNU as, C, Python | Boot sector in AT&T syntax, disk read, 32-bit C stage; Bochs debugging setup | 7 |
| [07-jackos-test-2024](07-jackos-test-2024) | Oct 2024 | Own BIOS boot sector, i386 protected mode | C, NASM | IDT, PIC, PIT at 50 Hz, PS/2 keyboard with FR/US layouts | 7 |
| [08-myos-2025](08-myos-2025) | Apr-May 2025 | Own BIOS boot sector, i386 protected mode | C, NASM | Drivers and libc as static libraries, VGA cursor, TTY with a memory-dump command | 5 |
| [09-newos-2025](09-newos-2025) | Sep 2025 | Two-stage BIOS bootloader, i386 protected mode | NASM, C | A20 (fast A20 + 8042 fallback) with check, C stage 2 reading the disk via ATA PIO and checking the kernel ELF | 2 |
| [10-uefi-os-2026](10-uefi-os-2026) | Jan 2026 | UEFI (gnu-efi), x86_64 long mode | C | UEFI loader: ELF64 `PT_LOAD` loading, page tables for a higher-half kernel, GOP framebuffer, memory map, `ExitBootServices`; the 64-bit kernel draws on the framebuffer and writes to COM1 | 7 |

Commit counts exclude the import merge commits.

## What you see when you boot them

| Generation | Result (checked by `./jackos test`) |
|---|---|
| 01 | VESA graphical shell: `mkdir`, `ls`, `cd`, `pwd`, `echo`, `cat`, `man` |
| 02 | Boots from its own boot sector and prints a greeting |
| 03/cpp | C++ kernel: prints its init steps, then keyboard scancodes |
| 03/mitc | `KJOS>` monitor (`help`, `nvram`) on screen and serial |
| 03/minixC | `$>` prompt from its own two-stage loader (no commands registered) |
| 03/templeOS | `$>` shell with `ls` / `clear`, FAT32 over ATA |
| 04 | Multiboot2 stub printing `OK` (Rust kernel never linked) |
| 05 | Linux interpreter: `int a = 1 + 2 * 3` then `a` prints `7`; also runs files |
| 06 | Reaches 32-bit protected mode, then waits in the (empty) kernel loader |
| 07 | IDT, PIC, timer and keyboard ready; typed keys are echoed |
| 08 | `>` shell: `hello` prints `Hello, World!` |
| 09 | Stage 2 checks the ELF kernel, loads its segments and jumps to it |
| 10 | UEFI boot to a 64-bit higher-half kernel drawing on the framebuffer |

## What I learned

- **The x86 boot path from the first byte.** 512-byte boot sectors at `0x7C00`
  with the `0x55AA` signature, BIOS `int 0x10`/`int 0x13`, enabling A20 (port
  `0x92` and the 8042 controller), building a GDT and far-jumping into 32-bit
  protected mode, and splitting the loader into a 16-bit stage and a C stage.
- **Letting someone else boot you.** Multiboot and Multiboot2 headers for GRUB,
  then UEFI: PE/COFF applications built with gnu-efi, the Simple File System
  protocol, `-fshort-wchar` and `-mno-red-zone`, and booting with OVMF.
- **Loading kernels as ELF.** Reading ELF headers and `PT_LOAD` program headers
  from disk or from a file, zeroing BSS, and linking higher-half kernels with
  separate VMA/LMA in linker scripts.
- **Interrupts.** IDT layout, assembly ISR/IRQ stubs that save registers and call
  C handlers, remapping the 8259 PIC, programming the PIT, and PS/2 keyboard
  scancode translation with several layouts.
- **Memory.** From a bump allocator to a block-table heap with `free`, a physical
  page allocator, and early paging (a boot page directory mapping the kernel high
  before enabling `CR0.PG`).
- **Storage.** ATA PIO in LBA mode (read and write), FAT16/FAT32 BIOS Parameter
  Blocks, FAT32 tables and directory entries, and an in-memory file tree.
- **Real mode from protected mode.** A BIOS32 trampoline that drops back to real
  mode to call VBE and set a VESA graphics mode, then returns.
- **Toolchains and debugging.** Building `i686-elf` GCC cross-compilers,
  freestanding C and C++ (no RTTI, no standard library), modular Makefiles
  (`Makefrag`, static driver libraries), `objdump` listings, QEMU `-d int` / `-s -S`
  with GDB, and Bochs's debugger.
- **Language implementation.** A parser-combinator front end, an IR tree and a
  tree-walking evaluator in C, checked with AddressSanitizer.

## Building without Docker

You need an `i686-elf` (and for 10, `x86_64-elf`) GCC/binutils cross-compiler (see the
[OSDev wiki guide](https://wiki.osdev.org/GCC_Cross-Compiler)) or any GCC that can emit
freestanding 32-bit code (`tools/docker/cross-wrappers.sh` shows the flags), plus NASM,
QEMU, `grub-mkrescue`/xorriso (01, 03/cpp, 04) and gnu-efi, mtools and OVMF (10). Then
`make` in any folder; override the toolchain prefix with `make CROSS=...`.

## Repository layout

```
01-jackos-2022/        GRUB kernel with GUI, shell and drivers (team project)
02-jackos-v2-2022/     own boot sector, heap, in-memory FS
03-jackos-lab-2023/    cpp/, mitc/, minixC/, templeOS/, dep_viewer/
04-rust-os-2024/       Multiboot2 stub for a Rust kernel
05-jos-c-2024/         toy language interpreter (userland)
06-jackos-grub-2024/   GNU as boot sector + C stage
07-jackos-test-2024/   boot sector, interrupts, keyboard
08-myos-2025/          library-based kernel layout, TTY
09-newos-2025/         two-stage BIOS bootloader
10-uefi-os-2026/       UEFI bootloader + 64-bit higher-half kernel
tools/docker/          build image (toolchain, GRUB, gnu-efi, OVMF, QEMU)
jackos                 build / run / test helper
```

## History

Each folder was imported from its original standalone repository with its full
commit history preserved (`git log -- <folder>` shows it). Only generated build
artifacts were stripped. Build fixes made in 2026 so that every generation builds
and boots standalone are in the most recent commits.

## Credits

- Hugo Marrassé ([pulk66-s](https://github.com/pulk66-s)): author of all generations.
- Théo Bori ([theobori](https://github.com/theobori)) and Thomy Lorenzatti:
  contributors to [01-jackos-2022](01-jackos-2022).
- Learning resources whose code patterns appear in some generations, credited in
  each folder's README: the [OSDev wiki](https://wiki.osdev.org),
  [cfenollosa/os-tutorial](https://github.com/cfenollosa/os-tutorial), Daniel
  McCarthy's PeachOS course, MIT 6.828 (JOS) and xv6, and Philipp Oppermann's
  "Writing an OS in Rust".

`01-jackos-2022` is MIT-licensed (see its `LICENSE`).
