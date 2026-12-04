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
# gnu-efi install locations (Debian/Ubuntu `gnu-efi` package defaults)
LIB_PATH		?= /usr/lib
INC_PATH		?= /usr/include
EFI_INC_PATH	?= $(INC_PATH)/efi
EFI_INC_PATH_64	:= $(EFI_INC_PATH)/x86_64

# ============================================================================
# Global toolchain configuration
# ============================================================================
# The EFI application is built with the host x86_64 toolchain, as gnu-efi
# expects (ELF shared object converted to PE32+ by objcopy).
CC				:= gcc
LD				:= ld
OBJCOPY			:= objcopy
OBJDUMP			:= objdump
# The kernel is freestanding: use a cross toolchain if available
# (`make CROSS=` uses the host gcc/ld, which works on x86_64 Linux).
CROSS			?= x86_64-elf-
KERNEL_CC		:= $(CROSS)gcc
KERNEL_LD		:= $(CROSS)ld

# ============================================================================
# Global compiler/linker flags (shared across all modules)
# ============================================================================
DEBUGFLAGS		:= -g3

# Base flags shared by all modules
BASE_CFLAGS		:= -W -Wall -Wextra -O2 \
				-fno-stack-protector -mno-red-zone \
				-ffreestanding -fno-builtin

# ============================================================================
# QEMU/OVMF configuration
# ============================================================================
OVMF_CODE		?= /usr/share/OVMF/OVMF_CODE_4M.fd
OVMF_VARS		?= /usr/share/OVMF/OVMF_VARS_4M.fd
# Writable copy of the UEFI variable store
VARS_COPY		:= ovmf_vars.fd
QEMU			?= qemu-system-x86_64
# e.g. QEMU_EXTRA="-enable-kvm" or QEMU_EXTRA="-display none"
QEMU_EXTRA		?=
QEMU_FLAGS		:= -m 512 -net none -serial stdio \
				-drive if=pflash,format=raw,readonly=on,file=$(OVMF_CODE) \
				-drive if=pflash,format=raw,file=$(VARS_COPY) \
				$(QEMU_EXTRA)

# Default target
all: boot kernel $(OS_IMG)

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
	$(RM) $(BOOT_SO_DUMP) $(BOOT_EFI_DUMP)
	$(RM) $(KERNEL_OBJ) $(KERNEL_ELF) $(KERNEL_OBJ_DUMP)
	$(RM) $(OS_IMG) $(VARS_COPY)

fclean: clean

re: fclean all

list_files: $(OS_IMG)
	mdir -i $< -/ ::

$(VARS_COPY): $(OVMF_VARS)
	cp $< $@

run: $(OS_IMG) $(VARS_COPY)
	$(QEMU) $(QEMU_FLAGS) -drive file=$<,format=raw,if=virtio

run_qemu: run

# ============================================================================
# Image creation target
# ============================================================================
$(OS_IMG): $(BOOT_EFI) $(KERNEL_ELF) startup.nsh
	$(RM) $@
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

.PHONY: all clean fclean re run run_qemu list_files
