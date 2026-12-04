##
## Makefile configuration file
## It contains everything that can be modified by the user
##
## @author: pulk66-s
## last update: 2023.09.20
##

# Must not be changed by the user
RELATIVE_ROOT_PATH	:=	.

# The name of the project
PROJECT_NAME		:= 	JackOS

# The path of all generated binaries
BIN_DIR				:=	$(RELATIVE_ROOT_PATH)/bin

# The name of the output file
OUTPUT_NAME 		:= 	$(PROJECT_NAME)
KERNEL_IMG			:= 	${BIN_DIR}/$(OUTPUT_NAME).iso

#########################
## Makefile log colors ##
#########################

NC		:=	\033[0m
RED		:=	\033[0;31m
GREEN	:=	\033[0;32m
YELLOW	:=	\033[0;33m

#######################
## Compiler binaries ##
#######################

CROSS		?=	i686-elf-
CC			:=	${CROSS}gcc
AS			:=	${CC}
LD			:=	${CROSS}ld
OBJDUMP		:=	${CROSS}objdump
OBJCOPY		:=	${CROSS}objcopy
QEMU		:=	qemu-system-i386
PYTHON		:=	python3

# Flags
CFLAGS				:=  -W -Wall -Wextra -ffreestanding -std=c99 -m32 -fno-stack-protector -fno-pie
ASFLAGS				:=	${CFLAGS}
LDFLAGS				:=	-m elf_i386
QEMU_DEBUG_FLAGS	:=	-s -S
QEMU_FLAGS			:=
QEMU_EXTRA			?=
