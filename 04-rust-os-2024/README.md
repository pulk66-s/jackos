# Rust OS attempt (2024)

A one-day start at a Rust kernel (March 2024).

## What is there

- A Multiboot2 header and a 32-bit NASM entry point that writes `OK` to the VGA
  text buffer at `0xB8000` and halts
- A GRUB config and Makefile that link the assembly into `isofiles/boot/kernel.bin`
  and build a bootable ISO with `grub-mkrescue`
- A Cargo project whose `src/main.rs` is still the default hosted "Hello, world!"
  (`fn main` with `println!`): there is no `#![no_std]` kernel, no target file and
  no `rust_main`, so no Rust code is linked into the kernel

## Build and run

Requires NASM, an `x86_64-elf-ld` (or any GNU `ld` that handles x86-64 ELF:
`make CROSS=`), `grub-mkrescue` with xorriso and mtools, and QEMU. On Fedora pass
`GRUB_MKRESCUE=grub2-mkrescue`.

```sh
make            # builds os.iso
make run        # qemu-system-x86_64 -cdrom os.iso
make fclean     # removes objects, kernel.bin and os.iso
```

`QEMU_EXTRA` adds QEMU options, for example `make run QEMU_EXTRA=-enable-kvm`.

## Status

Boots: GRUB loads the Multiboot2 kernel and a green `OK` appears in the top-left
corner, then the CPU halts (32-bit protected mode; long mode is never entered).
Abandoned after this step; the next generations went back to C.

## Acknowledgements

The Multiboot2 header and the `OK` boot code follow Philipp Oppermann's
"Writing an OS in Rust" (first edition, "A minimal x86 kernel").
