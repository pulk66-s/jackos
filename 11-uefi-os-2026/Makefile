NAME			:= efi_app
OS_IMG			:= $(NAME).img

LIB_PATH		:= /usr/lib
EFI_LIB_PATH	:= $(LIB_PATH)/gnu-efi
INC_PATH		:= /usr/include
EFI_INC_PATH	:= $(INC_PATH)/efi
EFI_INC_PATH_64	:= $(EFI_INC_PATH)/x86_64

CC				:= gcc
INC				:= -Iinclude -I$(EFI_INC_PATH) -I$(EFI_INC_PATH_64)
DEBUGFLAGS		:= -g3

BOOT_NAME		:= BOOTX64
BOOT_SO			:= $(BOOT_NAME).so
BOOT_SO_DUMP	:= $(BOOT_SO:.so=.so.S)
BOOT_EFI		:= $(BOOT_NAME).efi
BOOT_EFI_DUMP	:= $(BOOT_EFI:.efi=.efi.S)

# -fno-stack-protector Avoid gcc optimizations with stack
# -fpic Position Independent Code for EFI compatibility
# -fshort-wchar Use 2 bytes for wchar_t as required by UEFI spec (GCC default is 4 bytes)
CFLAGS			:= $(INC) -W -Wall -Wextra \
				-fno-stack-protector -fpic -fshort-wchar -mno-red-zone \
				-ffreestanding -fno-builtin

LD				:= ld
OBJCOPY			:= objcopy
OBJCPY_FLAGS	:= -O efi-app-x86_64 \
				-j .text -j .sdata -j .data -j .dynamic \
				-j .dynsym -j .rel -j .rela -j .reloc
OBJDUMP			:= objdump

# -Bsymbolic to avoid dynamic relocation issues, so that all symbols are resolved within the shared object
EFI_LIBS		:= -L$(LIB_PATH) -lefi -lgnuefi
LDFLAGS			:= -shared -Bsymbolic -nostdlib -znocombreloc \
				-T $(LIB_PATH)/elf_x86_64_efi.lds \
				$(LIB_PATH)/crt0-efi-x86_64.o

OVMF_PATH		:= /usr/share/OVMF
OVMF			:= $(OVMF_PATH)/OVMF_CODE_4M.fd
OVMF_VARS		:= ./OVMF_VARS_4M.fd
QEMU			:= qemu-system-x86_64
QEMU_FLAGS		:= -enable-kvm -m 512 -net none -boot menu=on \
				-drive if=pflash,format=raw,readonly=on,file=$(OVMF) \
				-drive if=pflash,format=raw,file=$(OVMF_VARS)

SRC				:= src/boot/uefi/boot.c
OBJ				:= $(SRC:.c=.o)
OBJDUMP_TARGET	:= $(OBJ:.o=.o.S)

all: $(OS_IMG)

clean:
	$(RM) $(OBJ) $(BOOT_SO) $(BOOT_EFI) $(OBJDUMP_TARGET)

fclean: clean
	$(RM) $(OS_IMG)

re: fclean all

list_files: $(OS_IMG)
	mdir -i $< -/ ::

$(OS_IMG): $(BOOT_EFI) $(if $(DEBUG), $(BOOT_EFI_DUMP))
	dd if=/dev/zero of=$@ bs=1M count=64
	mkfs.vfat $@
	mmd -i $@ ::/EFI
	mmd -i $@ ::/EFI/BOOT
	mcopy -o -i $@ $< ::/EFI/BOOT/
	mcopy -o -i $@ startup.nsh ::

$(BOOT_EFI): $(BOOT_SO) $(if $(DEBUG), $(BOOT_SO_DUMP))
	$(OBJCOPY) $(OBJCPY_FLAGS) $< $@

$(BOOT_SO): $(OBJ) $(if $(DEBUG), $(OBJDUMP_TARGET))
	$(LD) $(LDFLAGS) $< -o $@ $(EFI_LIBS)

run_qemu: $(OS_IMG)
	$(QEMU) $(QEMU_FLAGS) -drive file=$<,format=raw,if=virtio

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o.S: %.o
	$(OBJDUMP) -d $< > $@

%.efi.S: %.efi
	$(OBJDUMP) -d $< > $@

%.so.S: %.so
	$(OBJDUMP) -d $< > $@

.PHONY: all clean fclean re run_qemu list_files
