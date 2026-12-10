#!/usr/bin/env bash
# Assemble the browser demo into web/dist: static files only, any web server can host it.
# Needs Docker and npm. Build and test the images first: ./jackos test
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
IMAGE=${JACKOS_IMAGE:-jackos-dev:local}
V86=0.5.494
DIST=$ROOT/web/dist
mkdir -p "$DIST"/{images,shots,v86}
cp "$ROOT/web/index.html" "$DIST/"

# image <source> <name> [size limit]: v86 wants whole sectors and at least a floppy's worth of disk.
image() {
  head -c "${3:-64M}" "$ROOT/$1" > "$DIST/images/$2"
  local size; size=$(stat -c %s "$DIST/images/$2")
  [ "$size" -ge 1474560 ] || truncate -s 1474560 "$DIST/images/$2"
  truncate -s %512 "$DIST/images/$2"
}
image 01-jackos-2022/boot/JackOS.iso 01.iso
image 02-jackos-v2-2022/bin/os.bin 02.img
image 03-jackos-lab-2023/cpp/bin/JackOS.iso 03-cpp.iso
image 03-jackos-lab-2023/mitc/bin/MITJackos.img 03-mitc.img
image 03-jackos-lab-2023/minixC/bin/MJackOS.img 03-minixc.img
# 1 GiB of mostly zeros; the last sector it reads (root directory) is around 12.6 MB.
image 03-jackos-lab-2023/templeOS/bin/os.bin 03-temple.img 16M
image 04-rust-os-2024/os.iso 04.iso
image 06-jackos-grub-2024/bin/jos.iso 06.img
image 07-jackos-test-2024/myos.img 07.img
image 08-myos-2025/bin/apeos.img 08.img
image 09-newos-2025/build/os.img 09.img
cp "$ROOT/out/10.png" "$DIST/shots/10.png"   # UEFI and 64-bit: not supported by v86

TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
(cd "$TMP" && npm pack --silent "v86@$V86" >/dev/null && tar xzf v86-*.tgz)
cp "$TMP"/package/{build/libv86.js,build/v86.wasm,LICENSE} "$DIST/v86/"
docker run --rm "$IMAGE" cat /usr/share/seabios/bios.bin > "$DIST/v86/seabios.bin"
docker run --rm "$IMAGE" cat /usr/share/seabios/vgabios-stdvga.bin > "$DIST/v86/vgabios.bin"
chmod -R u=rwX,go=rX "$DIST"
echo "web/dist is ready: $(du -sh "$DIST" | cut -f1)"
