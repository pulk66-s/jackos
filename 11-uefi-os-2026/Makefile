# ============================================================================
# Global Makefile for UEFI OS Project
# ============================================================================
# This is the main Makefile that defines global configuration and coordinates
# the build process. Module-specific rules are defined in Makefrag files.
# ============================================================================

# Project configuration
NAME			:= efi_app
OS_IMG			:= $(NAME).img

# ============================================================================
# Global paths
# ============================================================================
LIB_PATH		:= /usr/lib
EFI_LIB_PATH	:= $(LIB_PATH)/gnu-efi
INC_PATH		:= /usr/include
EFI_INC_PATH	:= $(INC_PATH)/efi
EFI_INC_PATH_64	:= $(EFI_INC_PATH)/x86_64

# ============================================================================
# Global toolchain configuration
# ============================================================================
CC				:= gcc
LD				:= ld
OBJCOPY			:= objcopy
OBJDUMP			:= objdump

# ============================================================================
# Global compiler/linker flags (shared across all modules)
# ============================================================================
DEBUGFLAGS		:= -g3

# Base flags shared by all modules
BASE_CFLAGS		:= -W -Wall -Wextra \
				-fno-stack-protector -mno-red-zone \
				-ffreestanding -fno-builtin

# ============================================================================
# QEMU/OVMF configuration
# ============================================================================
OVMF_PATH		:= /usr/share/OVMF
OVMF			:= $(OVMF_PATH)/OVMF_CODE_4M.fd
OVMF_VARS		:= ./OVMF_VARS_4M.fd
QEMU			:= qemu-system-x86_64
QEMU_FLAGS		:= -enable-kvm -m 512 -net none -boot menu=on \
				-drive if=pflash,format=raw,readonly=on,file=$(OVMF) \
				-drive if=pflash,format=raw,file=$(OVMF_VARS)

# Default target
all: $(OS_IMG)

# ============================================================================
# Include module-specific build rules
# ============================================================================
include src/boot/Makefrag
include src/kernel/Makefrag

# ============================================================================
# Global targets
# ============================================================================

clean:
	$(RM) $(BOOT_OBJ) $(BOOT_SO) $(BOOT_EFI) $(BOOT_OBJDUMP_TARGET)
	$(RM) $(KERNEL_OBJ) $(KERNEL_ELF) $(KERNEL_OBJ_DUMP)

fclean: clean
	$(RM) $(OS_IMG)

re: fclean all

list_files: $(OS_IMG)
	mdir -i $< -/ ::

run_qemu: $(OS_IMG)
	$(QEMU) $(QEMU_FLAGS) -drive file=$<,format=raw,if=virtio

# ============================================================================
# Image creation target
# ============================================================================
$(OS_IMG): boot kernel
	dd if=/dev/zero of=$@ bs=1M count=64
	mkfs.vfat $@
	mmd -i $@ ::/EFI
	mmd -i $@ ::/EFI/BOOT
#	Copy bootloader to the EFI/BOOT/ directory
	mcopy -o -i $@ $(BOOT_EFI) ::/EFI/BOOT/
#	Copy kernel to the root of the image
	mcopy -o -i $@ $(KERNEL_ELF) ::
	mcopy -o -i $@ startup.nsh ::

# ============================================================================
# Global pattern rules
# ============================================================================
# Note: Module-specific pattern rules are defined in their respective Makefrags
# to avoid conflicts and allow per-module compiler flags

%.o.S: %.o
	$(OBJDUMP) -d $< > $@

%.efi.S: %.efi
	$(OBJDUMP) -d $< > $@

%.so.S: %.so
	$(OBJDUMP) -d $< > $@

.PHONY: all clean fclean re run_qemu list_files
