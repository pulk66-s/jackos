# JackOS (2022)

The first generation: a 32-bit x86 hobby kernel in C and NASM, started as a
student team project in March 2022 (originally named "Drunkos").

## Features

- Multiboot kernel loaded by GRUB (`boot/grub/grub.cfg`, `src/asm/entry.asm`), 32-bit protected mode
- GDT setup, IDT with ISR/IRQ stubs, PIC-driven interrupts, PIT timer
- PS/2 keyboard driver with US (default) and FR scancode tables, and a PS/2 mouse driver
- "Daniel" GUI layer: VESA/VBE graphics mode set through a BIOS32 trampoline
  (drop back to real mode to call `int 0x10`), pixel/square drawing and a bitmap font
- Graphical TTY with built-in commands: `ls`, `cd`, `pwd`, `mkdir`, `cat`, `echo`, `man`, `ping`, `clear`
  (`echo <file> <text>` writes into a file, `cat <file>` prints it; unknown commands print nothing)
- An older text-mode shell (`src/shell/`, with `help` and `setxkbmap`) is still initialised and
  receives key presses, but its VGA text output is hidden by the graphics mode
- In-memory file tree (create, list, read, write, change directory)
- Bump allocator (`malloc` without `free`) and a small string library

`src/boot/` also contains an earlier hand-written BIOS boot sector
(real mode, disk read, switch to protected mode). The current Makefile does not
use it; it builds a GRUB ISO instead.

## Build and run

Requires an `i386-elf` (or `i686-elf`) GCC cross-compiler and binutils, NASM,
`grub-mkrescue` (with xorriso and mtools) and QEMU. See [doc/Build.md](doc/Build.md).

```sh
make                # boot/JackOS.bin and the bootable boot/JackOS.iso
make run            # builds, then: qemu-system-x86_64 -cdrom boot/JackOS.iso
make fclean         # removes objects, kernel, ISO and build/
make CROSS=i686-elf- GRUB_MKRESCUE=grub2-mkrescue   # other toolchain prefix / Fedora GRUB
```

GRUB boots the kernel directly (`set timeout=0`). The ISO is built from a staging
directory (`build/iso`) holding only the kernel and `grub.cfg`.

## Status

Finished as a learning project, not maintained. Superseded by
[02-jackos-v2-2022](../02-jackos-v2-2022).

Builds with a current GCC and boots in QEMU to the graphical `$>` prompt; `mkdir`,
`ls`, `cd`, `pwd`, `echo`, `cat`, `man` and `clear` work. The file tree starts empty,
so `ls` prints nothing until something is created with `mkdir`.

Fixed when the project was brought back to life:

- globals were defined in headers, which fails to link with GCC 10+ (`-fno-common`);
  headers now declare them `extern` and each is defined once in a `.c` file
- `mkdir` only allocated the name of the new entry, so `echo`/`cat`/`cd` into it used
  uninitialised pointers; it now uses `create_empty_file`
- the scancode lookup checked `scancode > 58` against a 58-entry table (one entry past
  the end); `NB_CHAR` was also defined twice (keyboard and font), renamed `NB_KEYS`
- `grub-mkrescue` was run on the whole source tree, so a rebuild packed the previous
  ISO into the new one and failed

## Acknowledgements

The boot sector, port I/O, ISR/IRQ and timer code follow the structure of
[cfenollosa/os-tutorial](https://github.com/cfenollosa/os-tutorial); the BIOS32
real-mode call and VBE mode lookup follow a common public OS-tutorial pattern;
the [OSDev wiki](https://wiki.osdev.org) was the main reference.

## Authors

* **Hugo Marrassé** - [github](https://github.com/pulk66-s)
* **Théo Bori** - [github](https://github.com/theobori)
* **Thomy Lorenzatti** - README contribution

## License

JackOS is licensed under the MIT license (see [LICENSE](LICENSE)).
