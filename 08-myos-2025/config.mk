CROSS	?= i686-elf-
AS	:= nasm
CC	:= $(CROSS)gcc
LD 	:= $(CROSS)ld
AR	:= $(CROSS)ar
OBJCOPY	:= $(CROSS)objcopy

ABS_PATH		:= $(abspath $(dir $(lastword $(MAKEFILE_LIST))))

CFLAGS			:= -W -Wall -Wextra -m32 -ffreestanding -I $(ABS_PATH)/inc -I $(ABS_PATH)/bin/lib

BIN_FOLDER		:= $(ABS_PATH)/bin

# Boot
BIOS_BOOT_BIN	:= $(BIN_FOLDER)/boot/boot.bin

QEMU			?= qemu-system-i386
QEMU_EXTRA		?=

# KERNEL

KERNEL32_FULL	:= $(BIN_FOLDER)/kernel/kernel32.o
KERNEL32ELF		:= $(BIN_FOLDER)/kernel/kernel32.elf
KERNEL32BIN		:= $(BIN_FOLDER)/kernel/kernel32.bin

# OS

OS_NAME			:= apeos
OS_IMG			:= $(BIN_FOLDER)/$(OS_NAME).img

# Drivers

DRIVER_FOLDER	:= $(BIN_FOLDER)/driver

IO_PORT_LIB_NAME	:= io_port
VGA_LIB_NAME		:= vga
PS2_LIB_NAME		:= ps2

IO_PORT_DRIVER	:= $(DRIVER_FOLDER)/lib$(IO_PORT_LIB_NAME).a
VGA_DRIVER		:= $(DRIVER_FOLDER)/lib$(VGA_LIB_NAME).a
PS2_DRIVER		:= $(DRIVER_FOLDER)/lib$(PS2_LIB_NAME).a

# Libs

LIB_FOLDER		:= $(BIN_FOLDER)/lib
STRING_LIB_NAME	:= string
STRING_LIB		:= $(BIN_FOLDER)/lib/lib$(STRING_LIB_NAME).a

LIB_PATH		:= -L$(LIB_FOLDER) -L$(DRIVER_FOLDER)
