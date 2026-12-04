# Main Makefile

# Colors
RED 	= \033[0;31m
GREEN 	= \033[0;32m
NC 		= \033[0m

# Sources
KERNEL_SRC		= src/kernel/kernel.c					\
				src/kernel/gdt/gdt.c					\
				src/kernel/boot_sector.c				\
				src/kernel/memory/heap.c				\
				src/kernel/memory/kheap.c				\
				src/kernel/memory/malloc.c				\
				src/kernel/memory/free.c				\
				src/kernel/display/vga/clear.c			\
				src/kernel/display/vga/print.c			\
				src/kernel/idt/idt.c					\
				src/kernel/idt/init.c					\
				src/kernel/idt/handler.c				\
				src/kernel/fs/fat/fat32/calc.c			\
				src/kernel/fs/fat/fat32/header.c		\
				src/kernel/fs/fat/fat32/table.c			\
				src/kernel/fs/fat/fat32/init.c			\
				src/kernel/fs/fat/fat32/directory.c		\
				src/kernel/drivers/keyboard/init.c		\
				src/kernel/drivers/keyboard/layers.c	\
				src/kernel/drivers/keyboard/queue.c		\
				src/kernel/drivers/disk/disk.c			\
				src/kernel/disk/ata/read.c				\
				src/kernel/disk/ata/write.c				\
				src/kernel/disk/ata/convert.c			\
				src/kernel/tty/init.c					\
				src/kernel/tty/commands/launch.c		\
				src/kernel/tty/commands/list.c			\
				src/kernel/tty/commands/ls.c			\
				src/kernel/tty/commands/clear.c			\
				src/lib/mem/memset.c					\
				src/lib/mem/memcpy.c					\
				src/lib/queue/push.c					\
				src/lib/queue/create.c					\
				src/lib/queue/loop.c					\
				src/lib/dict/push.c						\
				src/lib/dict/get.c						\
				src/lib/string/strcmp.c					\

KERNEL_ASM_SRC	= src/kernel/kernel.asm					\
				src/kernel/gdt/gdt.asm					\
				src/kernel/idt/idt.asm					\

TESTS_SRC		= $(KERNEL_SRC)							\
				tests/init.c							\
				tests/vga.c								\
				tests/print.c							\
				tests/fat.c								\

BOOT_ASM_SRC	= src/boot/boot.asm
LINKER_SRC		= src/linker.ld

# Objects
KERNEL_ASM_OBJ	= $(KERNEL_ASM_SRC:.asm=.asm.o)
KERNEL_OBJ		= $(KERNEL_SRC:.c=.c.o)
ALL_KERNEL_OBJ	= $(KERNEL_OBJ) $(KERNEL_ASM_OBJ)
BOOT_ASM_OBJ	= $(BOOT_ASM_SRC:.asm=.asm.o)
KERNEL_FULL		= src/kernelfull.o
TESTS_OBJ		= $(TESTS_SRC:.c=.c.o)
ALL_TESTS_OBJ	= $(TESTS_OBJ) $(KERNEL_ASM_OBJ)

# Recipes use 'echo -e'
SHELL	= /bin/bash

# Compiler
CROSS	?= i686-elf-
CC		= $(CROSS)gcc
ASM		= nasm
LD		= $(CROSS)ld
OBJDUMP	= $(CROSS)objdump
QEMU	?= qemu-system-x86_64
QEMU_FLAGS	= -boot order=c

# Flags
CFLAGS		= -ffreestanding -fstrength-reduce -fomit-frame-pointer			\
			-finline-functions -Wno-unused-function -fno-builtin -W -Werror	\
			-Wno-unused-label -Wno-cpp -Wno-unused-parameter -nostdlib 		\
			-nostartfiles -nodefaultlibs -Wall -O0 -Iinc

# Binaries
BIN_FOLDER		= bin
BOOT_BIN		= $(BIN_FOLDER)/boot.bin
KERNEL_BIN		= $(BIN_FOLDER)/kernel.bin
KERNEL_TEST_BIN	= $(BIN_FOLDER)/kernel_test.bin
OS_BIN			= $(BIN_FOLDER)/os.bin

all: _setup $(BOOT_BIN) $(KERNEL_BIN)
	$(RM) $(OS_BIN)
	dd if=$(BOOT_BIN) >> $(OS_BIN)
	dd if=$(KERNEL_BIN) >> $(OS_BIN)
	dd if=/dev/zero bs=1 count=1 bs=1073741824 >> $(OS_BIN)

test: _setup $(BOOT_BIN) $(KERNEL_TEST_BIN)
	$(RM) $(OS_BIN)
	dd if=$(BOOT_BIN) >> $(OS_BIN)
	dd if=$(KERNEL_TEST_BIN) >> $(OS_BIN)
	dd if=/dev/zero bs=1 count=1 bs=1073741824 >> $(OS_BIN)

clean:
	$(RM) $(shell find . -name "*.o*")
	$(RM) $(shell find . -name "*.c.asm*")
	$(RM) $(shell find . -name "*.asm.asm*")

fclean: clean
	$(RM) $(BOOT_BIN) $(KERNEL_BIN) $(OS_BIN)

re: fclean all

run: all
	$(QEMU) $(QEMU_FLAGS) -drive format=raw,file=$(OS_BIN)

_setup:
	@echo -e "${GREEN}[LOG] Compiling everything...${NC}"
	mkdir -p $(BIN_FOLDER)

$(BOOT_BIN):
	@echo -e "${GREEN}[LOG] Compiling $(BOOT_ASM_SRC)...${NC}"
	$(ASM) -f bin $(BOOT_ASM_SRC) -o $(BOOT_BIN)

$(KERNEL_BIN): $(KERNEL_OBJ) $(KERNEL_ASM_OBJ)
	@echo -e "${GREEN}[LOG] Compiling ${ALL_KERNEL_OBJ}...${NC}"
	$(LD) -g -relocatable $(KERNEL_ASM_OBJ) $(KERNEL_OBJ) -o $(KERNEL_FULL)
	$(OBJDUMP) -S $(KERNEL_FULL) > $(KERNEL_FULL).asm
	$(CC) $(CFLAGS) -T $(LINKER_SRC) -o $(KERNEL_BIN) $(KERNEL_FULL)

$(KERNEL_TEST_BIN): $(TESTS_OBJ) $(KERNEL_ASM_OBJ)
	@echo -e "${GREEN}[LOG] Compiling ${ALL_TESTS_OBJ}...${NC}"
	$(LD) -g -relocatable $(KERNEL_ASM_OBJ) $(TESTS_OBJ) -o $(KERNEL_FULL)
	$(OBJDUMP) -S $(KERNEL_FULL) > $(KERNEL_FULL).asm
	$(CC) $(CFLAGS) -T $(LINKER_SRC) -o $(KERNEL_TEST_BIN) $(KERNEL_FULL)

%.c.o: %.c
	@echo -e "${GREEN}[LOG] Compiling $<...${NC}"
	$(CC) -c $< -o $@ $(CFLAGS)
	$(OBJDUMP) -S $@ > $<.asm

%.asm.o: %.asm
	@echo -e "${GREEN}[LOG] Compiling $<...${NC}"
	$(ASM) -f elf -g $< -o $@
	$(OBJDUMP) -S $@ > $<.asm

.PHONY: all test clean fclean re run _setup
