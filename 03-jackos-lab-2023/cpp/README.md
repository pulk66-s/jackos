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
`grub-mkrescue` and QEMU. Set `BIN_DIR` in `config.mk` to the folder containing the
cross-compiler binaries, then from this folder:

```sh
make            # builds the kernel and the GRUB ISO
make run_qemu   # boots it with qemu-system-i386 (serial on stdio)
```

The Docker setup and bundled cross-compiler archive mentioned in earlier versions
of this README are not part of this repository.

## Acknowledgements

The Multiboot entry (`src/boot/boot_sector.s`) and the cross-compiler checks in
`main.cpp` come from the OSDev wiki "Bare Bones" tutorial.
