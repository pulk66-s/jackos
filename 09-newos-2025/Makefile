CROSS     ?= i686-elf-
AS         = nasm
CC         = $(CROSS)gcc
LD         = $(CROSS)ld
OBJCOPY    = $(CROSS)objcopy
RM         = rm -f
QEMU      ?= qemu-system-i386
QEMU_EXTRA ?=

ASFLAGS    = -f bin
CFLAGS     = -ffreestanding -m32 -fno-pie -fno-asynchronous-unwind-tables -c -Wall -Wextra -I./inc
LDFLAGS    = -m elf_i386 -T linker.ld -nostdlib

BOOT_SRC   := src/boot/entry.asm
BOOT32_SRC := src/boot/boot32.c
BOOT32_OBJ := build/boot32.o
KERNEL_SRC := src/kernel/kernel.c
KERNEL_ENTRY_SRC := src/kernel/kernel_entry.asm

BOOT_BIN   := build/boot.bin
BOOT32_BIN := build/boot32.bin
BOOT32_ELF := build/boot32.elf
KERNEL_OBJ := build/kernel.o
KERNEL_ENTRY_OBJ := build/kernel_entry.o
KERNEL_ELF := build/kernel.elf

DISK_IMG   := build/os.img
BUILD_DIR  := build

all: $(DISK_IMG)

# Génère une image disque avec le bootloader + kernel
$(DISK_IMG): $(BOOT_BIN) $(BOOT32_BIN) $(KERNEL_ELF) | $(BUILD_DIR)
	dd if=/dev/zero of=$(DISK_IMG) bs=1M count=16
	dd if=$(BOOT_BIN) of=$(DISK_IMG) conv=notrunc
	dd if=$(BOOT32_BIN) of=$(DISK_IMG) bs=512 seek=1 conv=notrunc
	dd if=$(KERNEL_ELF) of=$(DISK_IMG) bs=512 seek=5 conv=notrunc

# Assemble bootloader (512 octets, binaire brut)
$(BOOT_BIN): $(BOOT_SRC) | $(BUILD_DIR)
	$(AS) $(ASFLAGS) $< -o $@

# Stage 1 ne charge que 4 secteurs (2048 octets) pour le stage 2
$(BOOT32_BIN): $(BOOT32_ELF) | $(BUILD_DIR)
	$(OBJCOPY) -O binary $< $@
	@test $$(stat -c %s $@) -le 2048 || { echo "$@ is larger than 4 sectors"; exit 1; }

$(BOOT32_ELF): $(BOOT32_OBJ)
	$(LD) -m elf_i386 -T src/boot/boot32.ld -nostdlib -o $@ $^

$(BOOT32_OBJ): $(BOOT32_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

# Compile kernel C en objet ELF 32 bits
$(KERNEL_OBJ): $(KERNEL_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(KERNEL_ENTRY_OBJ): $(KERNEL_ENTRY_SRC) | $(BUILD_DIR)
	$(AS) -f elf32 $< -o $@

# Link kernel avec linker.ld → ELF (kernel_entry.o fournit _start)
$(KERNEL_ELF): $(KERNEL_ENTRY_OBJ) $(KERNEL_OBJ)
	$(LD) $(LDFLAGS) -o $@ $^

# Crée le dossier build
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	$(RM) -r $(BUILD_DIR)

run: $(DISK_IMG)
	$(QEMU) -m 2G -drive format=raw,file=$(DISK_IMG) -boot c $(QEMU_EXTRA)

re: clean all

.PHONY: all clean run re
.DELETE_ON_ERROR:
