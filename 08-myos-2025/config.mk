AS	:= nasm
CC	:= gcc
LD 	:= ld

ABS_PATH		:= $(abspath $(dir $(lastword $(MAKEFILE_LIST))))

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
