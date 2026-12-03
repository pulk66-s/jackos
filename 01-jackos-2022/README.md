# JackOS (2022)

The first generation: a 32-bit x86 hobby kernel in C and NASM, started as a
student team project in March 2022 (originally named "Drunkos").

## Features

- Multiboot kernel loaded by GRUB (`boot/grub/grub.cfg`, `src/asm/entry.asm`), 32-bit protected mode
- GDT setup, IDT with ISR/IRQ stubs, PIC-driven interrupts, PIT timer
- PS/2 keyboard driver with switchable layouts (`setxkbmap` command) and PS/2 mouse driver
- "Daniel" GUI layer: VESA/VBE graphics mode set through a BIOS32 trampoline
  (drop back to real mode to call `int 0x10`), pixel/square drawing and a bitmap font
- Graphical TTY with built-in commands: `ls`, `cd`, `pwd`, `mkdir`, `cat`, `echo`, `man`, `ping`, `clear`
- In-memory file tree (create, list, read, write, change directory)
- Bump allocator (`malloc` without `free`) and a small string library

`src/boot/` also contains an earlier hand-written BIOS boot sector
(real mode, disk read, switch to protected mode). The current Makefile does not
use it; it builds a GRUB ISO instead.

## Build and run

Requires an `i386-elf` GCC cross-compiler, NASM, `grub-mkrescue` (with xorriso) and QEMU.
See [doc/Build.md](doc/Build.md).

```sh
make        # builds boot/JackOS.bin and boot/JackOS.iso
make run    # rebuilds and boots the ISO in qemu-system-x86_64
```

## Status

Finished as a learning project, not maintained. Superseded by
[02-jackos-v2-2022](../02-jackos-v2-2022).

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
