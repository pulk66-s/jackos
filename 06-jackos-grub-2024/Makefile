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

run: run_bochs

run_bochs:
	bochs -q

run_qemu:
	qemu-system-i386 -S -s ./bin/jos.iso
