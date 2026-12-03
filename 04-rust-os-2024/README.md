# Rust OS attempt (2024)

A one-day start at a Rust kernel (March 2024).

## What is there

- A Multiboot2 header and a 32-bit NASM entry point that writes `OK` to the VGA
  text buffer at `0xB8000` and halts
- A GRUB config and Makefile that link the assembly into `isofiles/boot/kernel.bin`
  and build a bootable ISO with `grub2-mkrescue`
- A Cargo project whose `src/main.rs` is still the default "Hello, world!":
  no Rust code is linked into the kernel yet

## Build and run

Requires NASM, GNU `ld`, `grub2-mkrescue` (or `grub-mkrescue`, edit `GRUB` in the
Makefile) with xorriso, and QEMU.

```sh
make        # builds os.iso
make run    # qemu-system-x86_64 os.iso
```

## Status

Abandoned after the boot step. The next generations went back to C.

## Acknowledgements

The Multiboot2 header and the `OK` boot code follow Philipp Oppermann's
"Writing an OS in Rust" (first edition, "A minimal x86 kernel").
