##
## Makefile configuration file
## It contains everything that can be modified by the user
##
## @author: pulk66-s
## last update: 2023.09.20
##

# Recipes use 'echo -e'
SHELL				:=	/bin/bash

# Must not be changed by the user
RELATIVE_ROOT_PATH	?=	.

# The name of the project
PROJECT_NAME		:= 	MJackOS

# The path of all generated binaries
BIN_DIR				:=	$(RELATIVE_ROOT_PATH)/bin

# The name of the output file
OUTPUT_NAME 		:= 	$(PROJECT_NAME)
# Raw disk image: boot sector + second stage + kernel ELF (not an ISO 9660 image)
KERNEL_IMG			:= 	${BIN_DIR}/$(OUTPUT_NAME).img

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

# Cross compiler prefix (put the cross compiler binaries in your PATH)
CROSS		?=	i686-elf-
CC			:=	${CROSS}gcc
AS			:=	${CC}
LD			:=	${CROSS}ld
OBJDUMP		:=	${CROSS}objdump
OBJCOPY		:=	${CROSS}objcopy
QEMU		?=	qemu-system-i386
PYTHON		:=	python3

# Flags
INCLUDES_FLAGS		:=	-I./${RELATIVE_ROOT_PATH} -I./${RELATIVE_ROOT_PATH}/include
CFLAGS				:=	${INCLUDES_FLAGS} -W -Wall -Wextra -nostdinc -fno-builtin -fno-stack-protector -MD -fno-omit-frame-pointer -gstabs -m32
ASFLAGS				:=	${CFLAGS}
LDFLAGS				:=	-m elf_i386
QEMU_DEBUG_FLAGS	:=	-s -S
QEMU_FLAGS			:=
