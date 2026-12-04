# JackOS C++

C++ implementation of JackOS (June-July 2023).

## Features

- Multiboot header and entry in GNU as, booted by GRUB from an ISO
- Freestanding C++ kernel: singleton `Kernel` object owning `VGA`, `GDT`, `IDT` and `Keyboard`
- GDT and IDT set up from C++ classes, ISR/IRQ handler classes, PIC remap
- PS/2 keyboard input through IRQ1
- Kernel heap (`Heap`, `HeapObject`) with heap-backed `HeapString` and `HeapArray` types

## How to run

You need an `i686-elf` C++ cross-compiler (`i686-elf-g++`, `i686-elf-as`), see the
[OSDev wiki tutorial](https://wiki.osdev.org/GCC_Cross-Compiler), plus
`grub-mkrescue`, `grub-file` (with xorriso) and QEMU. From this folder:

```sh
make            # bin/isodir/boot/JackOS.bin (checked with grub-file) and bin/JackOS.iso
make run        # builds, then boots it with qemu-system-i386 (serial on stdio)
make run_qemu   # boots without rebuilding
make fclean     # removes objects and bin/
make CROSS=/opt/cross/bin/i686-elf- GRUB_FILE=grub2-file GRUB_MKRESCUE=grub2-mkrescue   # Fedora
```

`make run` runs `qemu-system-i386 -accel tcg,thread=single -cpu core2duo -m 128
-no-reboot -drive format=raw,media=cdrom,file=bin/JackOS.iso -serial stdio -smp 1 -usb
-vga std` (`QEMU_FLAGS` in `config.mk`). Paths are relative to this folder, so the
project can be built from any checkout location.

The Docker setup and bundled cross-compiler archive mentioned in earlier versions
of this README are not part of this repository.

## Status

Stopped in July 2023. GRUB boots the kernel directly; it prints its initialisation
steps (GDT, IDT, keyboard) and a heap-allocated string, then each key press replaces
the screen with `Keyboard: <scancode>` (there is no scancode-to-character table yet).

Fixed when the project was brought back to life: the global `Kernel` singleton is
created by a C++ global constructor that nothing called, so `kernel_main` used a null
pointer and nothing was printed; the linker script now keeps `.init_array` and
`kernel_main` runs the constructors first. `config.mk` also defined the ISO folders
before `BIN_FOLDER` (with `:=`), which put them at `/isodir`.

## Acknowledgements

The Multiboot entry (`src/boot/boot_sector.s`) and the cross-compiler checks in
`main.cpp` come from the OSDev wiki "Bare Bones" tutorial.
