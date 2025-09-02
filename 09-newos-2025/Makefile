AS         = nasm
CC         = gcc
LD         = ld
OBJCOPY    = objcopy
RM         = rm -f

ASFLAGS    = -f bin
CFLAGS     = -ffreestanding -m32 -c -Wall -Wextra
LDFLAGS    = -m elf_i386 -T linker.ld -nostdlib

BOOT_SRC   := src/boot/entry.asm
BOOT32_SRC := src/boot/boot32.c
BOOT32_OBJ := $(BOOT32_SRC:.c=.o)
KERNEL_SRC := src/kernel/kernel.c

BOOT_BIN   := build/boot.bin
BOOT32_BIN := build/boot32.bin
BOOT32_ELF := build/boot32.elf
KERNEL_OBJ := build/kernel.o
KERNEL_ELF := build/kernel.elf
KERNEL_BIN := build/kernel.bin

DISK_IMG   := build/os.img
BUILD_DIR  := build

all: $(DISK_IMG)

# Génère une image disque avec le bootloader + kernel
$(DISK_IMG): $(BOOT_BIN) $(BOOT32_BIN) $(KERNEL_BIN) | $(BUILD_DIR)
	dd if=/dev/zero of=$(DISK_IMG) bs=1M count=16
	dd if=$(BOOT_BIN) of=$(DISK_IMG) conv=notrunc
	dd if=$(BOOT32_BIN) of=$(DISK_IMG) bs=512 seek=1 conv=notrunc
	dd if=$(KERNEL_BIN) of=$(DISK_IMG) bs=512 seek=2 conv=notrunc

# Assemble bootloader (512 octets, binaire brut)
$(BOOT_BIN): $(BOOT_SRC) | $(BUILD_DIR)
	$(AS) $(ASFLAGS) $< -o $@

$(BOOT32_BIN): $(BOOT32_ELF) | $(BUILD_DIR)
	$(OBJCOPY) -O binary $< $@

$(BOOT32_ELF): $(BOOT32_OBJ)
	$(LD) -m elf_i386 -T src/boot/boot32.ld -nostdlib -o $@ $^

src/boot/%.o: src/boot/%.c
	$(CC) $(CFLAGS) $< -o $@

# Compile kernel C en objet ELF 32 bits
$(KERNEL_OBJ): $(KERNEL_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

# Link kernel avec linker.ld → ELF
$(KERNEL_ELF): $(KERNEL_OBJ)
	$(LD) $(LDFLAGS) -o $@ $^

# Convertit l'ELF en binaire plat
$(KERNEL_BIN): $(KERNEL_ELF)
	$(OBJCOPY) -O binary $< $@

# Crée le dossier build
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	$(RM) -r $(BUILD_DIR)

run: $(DISK_IMG)
	qemu-system-i386 -m 2G -hda $(DISK_IMG) -boot c -enable-kvm

re: clean all

.PHONY: all clean run re
