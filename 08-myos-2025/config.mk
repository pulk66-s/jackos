AS	:= nasm
CC	:= gcc
LD 	:= ld

ABS_PATH		:= $(abspath $(dir $(lastword $(MAKEFILE_LIST))))

CFLAGS			:= -W -Wall -Wextra -m32 -ffreestanding -I $(ABS_PATH)/inc -I $(ABS_PATH)/bin/lib

BIN_FOLDER		:= $(ABS_PATH)/bin

# Boot
BIOS_BOOT_BIN	:= $(BIN_FOLDER)/boot/boot.bin

QEMU			:= qemu-system-x86_64

# KERNEL

KERNEL32_FULL	:= $(BIN_FOLDER)/kernel/kernel32.o
KERNEL32ELF		:= $(BIN_FOLDER)/kernel/kernel32.elf
KERNEL32BIN		:= $(BIN_FOLDER)/kernel/kernel32.bin

# OS

OS_NAME			:= apeos
OS_IMG			:= $(BIN_FOLDER)/$(OS_NAME).img

# Drivers

# Libs

LIB_FOLDER		:= $(BIN_FOLDER)/lib
STRING_LIB_NAME	:= string
STRING_LIB		:= $(BIN_FOLDER)/lib/lib$(STRING_LIB_NAME).a
