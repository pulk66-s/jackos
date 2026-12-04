#!/bin/sh
# Create <target>-gcc, -g++, -ld, -as, -objcopy... wrappers around the host toolchain.
# A real i686-elf cross compiler works too: just put it first in PATH.
set -e
D=${1:-/opt/cross/bin}; mkdir -p "$D"
FREESTANDING="-fno-pie -fno-pic -fno-stack-protector -fcf-protection=none -fno-asynchronous-unwind-tables -fno-unwind-tables -U__linux__ -U__gnu_linux__ -Ulinux"
w() { printf '#!/bin/sh\nexec %s "$@"\n' "$2" > "$D/$1"; chmod +x "$D/$1"; }
for t in i686-elf i386-elf; do
  w $t-gcc "gcc -m32 $FREESTANDING"
  w $t-cc  "gcc -m32 $FREESTANDING"
  w $t-g++ "g++ -m32 $FREESTANDING -fno-exceptions -fno-rtti"
  w $t-ld  "ld -m elf_i386 --build-id=none"
  w $t-as  "as --32"
  for b in objcopy objdump ar nm strip readelf ranlib; do w $t-$b "$b"; done
done
w x86_64-elf-gcc "gcc -m64 $FREESTANDING"
w x86_64-elf-g++ "g++ -m64 $FREESTANDING -fno-exceptions -fno-rtti"
w x86_64-elf-ld  "ld -m elf_x86_64 --build-id=none"
w x86_64-elf-as  "as --64"
for b in objcopy objdump ar nm strip readelf ranlib; do w x86_64-elf-$b "$b"; done
