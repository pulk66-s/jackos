##
## This Mafile contains every variable that can be updated
## to fit your needs.
##

###########################
### UPDATABLE VARIABLES ###
###########################

# Echo color
export COLOR_RED 		:= $$(printf '\033[0;31m')
export COLOR_GREEN 		:= $$(printf '\033[0;32m')
export COLOR_YELLOW		:= $$(printf '\033[0;33m')
export NO_COLOR			:= $$(printf '\033[0m')

## Names information

# Other
# Folder containing this file (cpp/), whatever Makefile includes it
export PROJECT_FOLDER	:= $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
export PROJECT_NAME		:= JackOS
export BIN_FOLDER		:= ${PROJECT_FOLDER}/bin
export LINKER_FILE		:= ${PROJECT_FOLDER}/src/linker.ld
export GRUB_CFG			:= ${PROJECT_FOLDER}/src/grub.cfg

# ISO folder for GRUB (must come after BIN_FOLDER, := expands immediately)
export ISO_FOLDER		:= ${BIN_FOLDER}/isodir
export ISO_BOOT_FOLDER	:= ${ISO_FOLDER}/boot
export ISO_GRUB_FOLDER	:= ${ISO_BOOT_FOLDER}/grub
export ISO_NAME			:= ${BIN_FOLDER}/${PROJECT_NAME}.iso
export BIN_NAME			:= ${ISO_BOOT_FOLDER}/${PROJECT_NAME}.bin

# Cross compiler prefix (put the cross compiler binaries in your PATH)
export CROSS			?= i686-elf-

# GRUB tools (grub2-file / grub2-mkrescue on Fedora)
export GRUB_FILE		?= grub-file
export GRUB_MKRESCUE	?= grub-mkrescue

# ASM Cross Compiler
export ASM_CC 			:= ${CROSS}as
export ASM_FLAGS 		:=

# C++ Cross Compiler
export CPP_CC 			:= ${CROSS}g++
export CPP_INCLUDES		:= -I ${PROJECT_FOLDER}/src/libs/ -I ${PROJECT_FOLDER}/src/
export CPP_FLAGS		:= -ffreestanding -O2 -W -Wall -Wextra -fno-exceptions -fno-rtti ${CPP_INCLUDES}
export CPP_LINKER_FLAGS	:= -T $(LINKER_FILE) -o ${BIN_NAME} -ffreestanding -O2 -nostdlib -lgcc

## Run executable
export QEMU				?= qemu-system-i386
export QEMU_FLAGS		:= -accel tcg,thread=single	\
	-cpu core2duo                                  	\
	-m 128                                         	\
	-no-reboot                                     	\
	-drive format=raw,media=cdrom,file=${ISO_NAME}	\
	-serial stdio                                  	\
	-smp 1                                         	\
	-usb                                           	\
	-vga std
