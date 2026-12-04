# UEFI OS (2026)

The latest generation (January 2026): a UEFI bootloader for x86_64 written in C
with gnu-efi, which loads a 64-bit higher-half ELF kernel from the EFI system
partition and jumps to it. The kernel paints the GOP framebuffer, draws a line
of text and greets on the COM1 serial port.

## What it does

Bootloader (`BOOTX64.efi`, `src/boot/`):

- Built with gnu-efi (ELF shared object turned into PE32+ by
  `objcopy -O efi-app-x86_64`)
- Small file-system abstraction over the UEFI Simple File System protocol:
  init, list root directory, open, get file info, read, close
- Leveled logger (error/warn/info/debug) on the UEFI console
- ELF64 loader: validates the header (magic, class, `ET_EXEC`, `EM_X86_64`),
  allocates `EfiLoaderData` pages at the kernel's physical load address
  (`p_paddr`, falling back to any address if it is taken), copies every
  `PT_LOAD` segment and zeroes the rest (`.bss`)
- Page tables (`src/boot/paging.c`): copies the lower half of the firmware's
  PML4 (identity mapping of physical memory) and maps the kernel's virtual
  range (`0xFFFFFFFF80000000`) onto the pages it was loaded into, with 4 KiB
  pages
- Reads the GOP framebuffer (base, size, resolution, pitch, pixel format) and
  the memory map, calls `ExitBootServices` (retrying with a fresh map key on
  `EFI_INVALID_PARAMETER`), loads the new CR3 and calls the kernel entry with
  a `struct boot_info *` (`include/boot.h`) in `rdi`

Kernel (`kernel.elf`, `src/kernel/`):

- Linked higher-half: VMA `0xFFFFFFFF80000000`, LMA `0x100000`, built with
  `-mcmodel=kernel -mgeneral-regs-only`
- Initialises COM1 (`0x3F8`, 115200 8N1) and prints
  `JackOS kernel: hello from 64-bit`, then the framebuffer size and the number
  of memory map entries
- Fills the framebuffer and draws `JackOS kernel: hello from 64-bit` with a
  built-in 8x8 font (subset of the public domain font8x8 by Daniel Hepper),
  scaled 3x
- Halts in a `hlt` loop

Disk image: 64 MiB FAT image with `EFI/BOOT/BOOTX64.efi`, `kernel.elf` and
`startup.nsh`, built with mtools (no root, no loop device).

## Build and run

Requires `gcc`, GNU `ld`/`objcopy`, gnu-efi (headers in `/usr/include/efi`,
`crt0-efi-x86_64.o`, `elf_x86_64_efi.lds`, `libefi.a`, `libgnuefi.a` in
`/usr/lib`), `dosfstools`, `mtools`, `qemu-system-x86_64` and OVMF.

```sh
make                          # efi_app.img
make run                      # boots it with OVMF, serial on the terminal
make run QEMU_EXTRA=-enable-kvm
make list_files               # lists the image contents
make DEBUG=1                  # also writes objdump listings
make clean
```

Variables that can be overridden:

| Variable     | Default                              | Purpose                                  |
|--------------|--------------------------------------|------------------------------------------|
| `CROSS`      | `x86_64-elf-`                        | kernel toolchain prefix (`CROSS=` uses the host gcc/ld) |
| `LIB_PATH`   | `/usr/lib`                           | gnu-efi libraries, crt0 and linker script |
| `INC_PATH`   | `/usr/include`                       | parent of the gnu-efi `efi/` headers     |
| `OVMF_CODE`  | `/usr/share/OVMF/OVMF_CODE_4M.fd`    | firmware code (read-only)                |
| `OVMF_VARS`  | `/usr/share/OVMF/OVMF_VARS_4M.fd`    | variable store, copied to `ovmf_vars.fd` |
| `QEMU_EXTRA` | (empty)                              | extra QEMU options                       |

Headless boot used to check it:

```sh
qemu-system-x86_64 -m 512 -net none \
  -drive if=pflash,format=raw,readonly=on,file=/usr/share/OVMF/OVMF_CODE_4M.fd \
  -drive if=pflash,format=raw,file=ovmf_vars.fd \
  -drive file=efi_app.img,format=raw,if=virtio \
  -display none -serial file:serial.log -monitor stdio
```

`serial.log` ends with the bootloader log followed by:

```
JackOS kernel: hello from 64-bit
JackOS kernel: framebuffer 1280x800, memory map 128 entries
```

## Status

The boot path works end to end under QEMU + OVMF: firmware, bootloader,
`ExitBootServices`, higher-half kernel, framebuffer and serial output.

## Limits

- The kernel has no GDT, IDT or interrupt handling of its own: it runs on the
  firmware's GDT, its stack and its identity-mapped page tables (kept in boot
  services memory, which the kernel must not reuse yet).
- The memory map is handed over but not used (no physical allocator).
- Only 4-level paging is supported (no LA57).
- Only 32-bit RGB/BGR framebuffers are handled; the font only has the glyphs
  of the greeting.
- Tested on QEMU with OVMF only, not on real hardware.
