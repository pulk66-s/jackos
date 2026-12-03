# APEOS (2025)

A 2025 restart organised as a set of static libraries: drivers and a small libc
are built as `.a` archives and linked into the kernel. The original README described
it as a UEFI OS; the code that exists boots through BIOS. UEFI came later in
[11-uefi-os-2026](../11-uefi-os-2026).

## Features

- NASM boot sector: BIOS `int 0x13` read to `0x7e00`, hex/number printing for
  debugging, GDT, switch to 32-bit protected mode
- Drivers built as static libraries: port I/O (`libio_port.a`), VGA text and
  hardware cursor (`libvga.a`), PS/2 keyboard (`libps2.a`)
- String library (`libstring.a`: `strlen`, `strcmp`, `strncmp`, `strrev`)
- 32-bit kernel with a TTY: prompt, `hello`, `clear`, and an `x <hex address>`
  command to dump memory

## Build

Requires `nasm`, `gcc` with 32-bit support (`-m32`) and GNU `ld`.

```sh
make    # builds bin/boot/boot.bin, the libraries and bin/kernel/kernel32.bin
```

`make run_bios_boot` expects `bin/apeos.img`, but no rule assembles the boot
sector and kernel into that image yet, and the boot sector jumps to `0x7e00` while
the kernel is linked at `0x100000`. `res` is a leftover build log.

## Status

Work in progress, abandoned in May 2025.
