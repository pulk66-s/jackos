# UEFI OS (2026)

The latest generation (January 2026): a UEFI bootloader for x86_64 written in C
with gnu-efi, which loads a 64-bit ELF kernel from the EFI system partition.

## Features

- `BOOTX64.efi` built with gnu-efi (PE/COFF via `objcopy -O efi-app-x86_64`)
- Small file-system abstraction over the UEFI Simple File System protocol:
  init, list root directory, open, get file info, read, close
- Leveled logger (error/warn/info/debug) on the UEFI console
- ELF64 validation (magic, class, `ET_EXEC`, `EM_X86_64`) and scan of `PT_LOAD`
  program headers to compute the kernel's memory footprint
- Kernel skeleton linked as a higher-half ELF (VMA `0xFFFFFFFF80000000`,
  LMA `0x100000`) that halts in a loop
- Disk image: 64 MiB FAT image with `EFI/BOOT/BOOTX64.efi`, `kernel.elf` and
  `startup.nsh`, built with mtools

## Build and run

Requires `gcc`, GNU `ld`/`objcopy`, gnu-efi (headers in `/usr/include/efi`,
libraries in `/usr/lib`), `dosfstools`, `mtools`, QEMU and OVMF
(`/usr/share/OVMF/OVMF_CODE_4M.fd`; copy `OVMF_VARS_4M.fd` into this folder).

```sh
make             # efi_app.img
make run_qemu    # boots it with OVMF under qemu-system-x86_64 (uses KVM)
make list_files  # lists the image contents
make DEBUG=1     # also writes objdump listings
```

## Status

Work in progress. The latest commit is a mid-edit snapshot: the page allocation
call in `load_kernel_in_memory` (`src/boot/boot.c`) is unfinished and does not
compile. The previous commit (`reading kernel.elf`) opens and reads the kernel
file from the boot partition. Jumping to the kernel, the memory map and
`ExitBootServices` are not done yet.
