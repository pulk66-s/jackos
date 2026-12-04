# APEOS (2025)

A 2025 restart organised as a set of static libraries: drivers and a small libc
are built as `.a` archives and linked into the kernel. The original README described
it as a UEFI OS; the code that exists boots through BIOS. UEFI came later in
[10-uefi-os-2026](../10-uefi-os-2026).

## Features

- NASM boot sector: BIOS `int 0x13` read to `0x7e00`, hex/number printing for
  debugging, GDT, switch to 32-bit protected mode
- Drivers built as static libraries: port I/O (`libio_port.a`), VGA text and
  hardware cursor (`libvga.a`), PS/2 keyboard (`libps2.a`)
- String library (`libstring.a`: `strlen`, `strcmp`, `strncmp`, `strrev`)
- 32-bit kernel with a TTY: prompt, `hello`, `clear`, and an `x <hex address>`
  command to dump memory

## Build and run

Requires `nasm`, an `i686-elf` toolchain (`CROSS` in `config.mk`; `make CROSS=`
uses the host `gcc`, which gets `-m32`), coreutils `dd`/`truncate`, and QEMU.

```sh
make        # builds the libraries, bin/boot/boot.bin, bin/kernel/kernel32.bin
            # and the raw disk image bin/apeos.img (1 MiB)
make run    # qemu-system-i386 -drive format=raw,file=bin/apeos.img
make fclean
```

`QEMU_EXTRA` adds QEMU options. The boot sector reads 16 sectors (8 KiB) of kernel
from sector 2 to `0x7e00` and jumps there; the kernel is linked at `0x7e00`.

The keyboard map is AZERTY: on a QWERTY keyboard type `a` with `q`, `z` with `w`,
and `m` with `;`. Digits need Shift, as on a French keyboard.

## Status

Boots to a `>` prompt; `hello` prints `Hello, World!`, `clear` clears the screen,
other input prints `Unknown command <input>`. Abandoned in May 2025. Fixed after
the fact: the kernel was linked at `0x100000` but loaded and run at `0x7e00` (it
only worked because the host compiler produced position-independent code), and
the 32-bit stack pointer was left unset.
