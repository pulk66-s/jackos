# Build & run environment for every JackOS generation.
# Provides i686-elf-* / i386-elf-* / x86_64-elf-* tool names backed by the host GCC
# (freestanding flags), NASM, GRUB, xorriso, gnu-efi, OVMF and QEMU.
FROM ubuntu:24.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential gcc-multilib g++-multilib clang lld nasm binutils \
    gnu-efi grub-pc-bin grub-common xorriso mtools dosfstools \
    qemu-system-x86 ovmf python3 python3-pil imagemagick file make cmake \
    && rm -rf /var/lib/apt/lists/*
COPY cross-wrappers.sh /usr/local/bin/cross-wrappers.sh
RUN sh /usr/local/bin/cross-wrappers.sh /opt/cross/bin
ENV PATH=/opt/cross/bin:$PATH
WORKDIR /src
