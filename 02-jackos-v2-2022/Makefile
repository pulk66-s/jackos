BOOT			= ./src/boot
BIN				= ./bin
BUILD			= ./build
UTILS			= ./src/utils
GDT				= ./src/gdt
HEAP			= ./src/heap
FS				= ./src/fs
TYPES			= ./src/types
ERROR_LIB		= $(UTILS)/error
STRING_LIB		= $(UTILS)/string
VGA_LIB			= $(UTILS)/VGA
MEM_LIB			= $(UTILS)/memory
KERNEL			= ./src/kernel
LINKER			= ./src/linker.ld
KERNEL_BIN		= $(BIN)/kernel.bin
KERNEL_BUILD	= $(BUILD)/kernelfull.o
OS_BIN			= $(BIN)/os.bin

NASM			= nasm
BOOT_SRC		= $(BOOT)/boot.asm
BOOT_BIN		= $(BIN)/boot.bin
BOOT_FLAGS		= -f bin

CROSS			?= i686-elf-
CC				= $(CROSS)gcc
INCLUDES		= -I./src -I$(UTILS) -I$(TYPES)
CFLAGS			= -g -ffreestanding -falign-jumps -falign-functions -falign-labels -falign-loops -fstrength-reduce -fomit-frame-pointer -finline-functions -Wno-unused-function -fno-builtin -Werror -Wno-unused-label -Wno-cpp -Wno-unused-parameter -nostdlib -nostartfiles -nodefaultlibs -Wall -O0 $(INCLUDES)
SRC				= $(KERNEL)/kernel.c \
				$(GDT)/gdt.c \
				$(GDT)/init.c \
				$(HEAP)/heap.c \
				$(HEAP)/alloc.c \
				$(HEAP)/free.c \
				$(FS)/init.c \
				$(FS)/info.c \
				$(FS)/create.c \
				$(FS)/mv.c \
				$(FS)/get.c \
				$(FS)/write.c \
				$(FS)/read.c \
				$(ERROR_LIB)/panic.c \
				$(VGA_LIB)/print.c \
				$(VGA_LIB)/config.c \
				$(VGA_LIB)/clear.c \
				$(STRING_LIB)/strlen.c \
				$(STRING_LIB)/itoa.c \
				$(STRING_LIB)/revstr.c \
				$(STRING_LIB)/strcat.c \
				$(STRING_LIB)/strdup.c \
				$(STRING_LIB)/split.c \
				$(STRING_LIB)/strcmp.c \
				$(MEM_LIB)/memset.c \
				$(MEM_LIB)/malloc.c \
				$(MEM_LIB)/free.c \

OBJ				= $(SRC:.c=.o)

ASM_FLAGS		= -f elf -g
ASM_SRC			= $(KERNEL)/entry_point.asm \
				$(GDT)/lgdt.asm \

ASM_OBJ			= $(ASM_SRC:.asm=.o)
KERNEL_FILES	= $(ASM_OBJ) \
				$(OBJ)

LD				= $(CROSS)ld
LDFLAGS			= -g -relocatable

QEMU			?= qemu-system-i386

all: boot_bin kernel_bin
	$(RM) $(OS_BIN)
	dd if=$(BOOT_BIN) 					>> $(OS_BIN)
	dd if=$(KERNEL_BIN) 				>> $(OS_BIN)
	dd if=/dev/zero bs=1048576 count=16 >> $(OS_BIN)

qemu: all
	$(QEMU) -drive format=raw,file=$(OS_BIN)

run: qemu

boot_bin:
	mkdir -p $(BIN)
	$(NASM) $(BOOT_FLAGS) $(BOOT_SRC) -o $(BOOT_BIN)

kernel_bin: $(KERNEL_FILES)
	mkdir -p $(BUILD) $(BIN)
	$(LD) $(LDFLAGS) $(KERNEL_FILES) -o $(KERNEL_BUILD)
	$(CC) $(CFLAGS) -T $(LINKER) -o $(KERNEL_BIN) -ffreestanding -O0 -nostdlib $(KERNEL_BUILD)

clean:
	$(RM) $(OBJ)
	$(RM) $(ASM_OBJ)
	$(RM) $(KERNEL_BIN)
	$(RM) $(BOOT_BIN)
	$(RM) $(BUILD)/*.o
	$(RM) $(KERNEL_BUILD)

fclean: clean
	$(RM) $(OS_BIN)

re: fclean all

%.o: %.c
	$(CC) $(CFLAGS) -std=gnu99 -c $< -o $@

%.o: %.asm
	$(NASM) $(ASM_FLAGS) $< -o $@

.PHONY: all qemu run boot_bin kernel_bin clean fclean re
