ISO_FILES	= isofiles
KERNEL_BIN	= $(ISO_FILES)/boot/kernel.bin
ISO_NAME	= os.iso
LINKER_FILE	= src/linker.ld
QEMU		?= qemu-system-x86_64
QEMU_FLAGS	= -cdrom
QEMU_EXTRA	?=

CARGO		= cargo
CROSS		?= x86_64-elf-
LD			= $(CROSS)ld
LD_FLAGS	= -n -T $(LINKER_FILE)
NASM		= nasm
NASM_FLAGS	= -felf64
GRUB_MKRESCUE	?= grub-mkrescue

BOOT_SRC	= src/boot/boot.asm \
	src/boot/multiboot_header.asm

BOOT_OBJ	= $(BOOT_SRC:.asm=.o)

all: build

run: $(ISO_NAME)
	$(QEMU) $(QEMU_FLAGS) $< $(QEMU_EXTRA)

build: $(ISO_NAME)

$(ISO_NAME): $(KERNEL_BIN)
	$(GRUB_MKRESCUE) -o $@ $(ISO_FILES)

$(KERNEL_BIN): $(BOOT_OBJ)
	$(LD) $(LD_FLAGS) -o $@ $(BOOT_OBJ)

build_boot: $(BOOT_OBJ)

%.o: %.asm
	$(NASM) $(NASM_FLAGS) $< -o $@

clean:
	$(RM) $(BOOT_OBJ)
	$(RM) $(KERNEL_BIN)

fclean: clean
	$(RM) $(ISO_NAME)

re: fclean all

.PHONY: all run build build_boot clean fclean re

