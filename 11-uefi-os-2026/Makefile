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
# Global compiler/linker flags
# ============================================================================
INC				:= -Iinclude -I$(EFI_INC_PATH) -I$(EFI_INC_PATH_64)
DEBUGFLAGS		:= -g3

# -fno-stack-protector Avoid gcc optimizations with stack
# -fpic Position Independent Code for EFI compatibility
# -fshort-wchar Use 2 bytes for wchar_t as required by UEFI spec (GCC default is 4 bytes)
CFLAGS			:= $(INC) -W -Wall -Wextra \
				-fno-stack-protector -fpic -fshort-wchar -mno-red-zone \
				-ffreestanding -fno-builtin

OBJCPY_FLAGS	:= -O efi-app-x86_64 \
				-j .text -j .sdata -j .data -j .dynamic \
				-j .dynsym -j .rel -j .rela -j .reloc

# -Bsymbolic to avoid dynamic relocation issues, so that all symbols are resolved within the shared object
EFI_LIBS		:= -L$(LIB_PATH) -lefi -lgnuefi
LDFLAGS			:= -shared -Bsymbolic -nostdlib -znocombreloc \
				-T $(LIB_PATH)/elf_x86_64_efi.lds \
				$(LIB_PATH)/crt0-efi-x86_64.o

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

# ============================================================================
# Include module-specific build rules
# ============================================================================
include src/boot/uefi/Makefrag

# ============================================================================
# Global targets
# ============================================================================
all: $(OS_IMG)

clean:
	$(RM) $(BOOT_OBJ) $(BOOT_SO) $(BOOT_EFI) $(BOOT_OBJDUMP_TARGET)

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
$(OS_IMG): $(BOOT_EFI) $(if $(DEBUG), $(BOOT_EFI_DUMP))
	dd if=/dev/zero of=$@ bs=1M count=64
	mkfs.vfat $@
	mmd -i $@ ::/EFI
	mmd -i $@ ::/EFI/BOOT
	mcopy -o -i $@ $< ::/EFI/BOOT/
	mcopy -o -i $@ startup.nsh ::

# ============================================================================
# Global pattern rules
# ============================================================================
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o.S: %.o
	$(OBJDUMP) -d $< > $@

%.efi.S: %.efi
	$(OBJDUMP) -d $< > $@

%.so.S: %.so
	$(OBJDUMP) -d $< > $@

.PHONY: all clean fclean re run_qemu list_files
