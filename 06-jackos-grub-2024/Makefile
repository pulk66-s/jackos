##
## Project Makefile
## This Makefile compiles everything related to the Jack Operating System project
##

# default target
all: os_build

##################################
## Compile the operating system ##
##################################

SRC_DIR	:= ./src

include ./mk/config.mk

os_build:
	${MAKE} -C ${SRC_DIR}

os_clean:
	${MAKE} -C ${SRC_DIR} clean

os_fclean:
	${MAKE} -C ${SRC_DIR} fclean

os_re:
	${MAKE} -C ${SRC_DIR} re

##################################
## Running the operating system ##
##################################

# bin/jos.iso is a raw disk image (boot sector + boot stage + kernel), not an ISO 9660 file
run: run_qemu

run_bochs: os_build
	bochs -q

run_qemu: os_build
	${QEMU} -drive format=raw,file=./bin/jos.iso ${QEMU_EXTRA}

clean: os_clean

fclean: os_fclean

re: os_re

.PHONY: all os_build os_clean os_fclean os_re run run_bochs run_qemu clean fclean re
