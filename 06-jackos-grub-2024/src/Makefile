##
## Sources Makefile
## Compile all the sources of the Jack Operating System
##

# Default target: build
all: build

include ../mk/config.mk

# Adding flags
ASFLAGS	+= -I../inc
CFLAGS	+= -I../inc

# Folder paths
BIN_DIR		:= ../bin
OBJ_DIR		:= ${BIN_DIR}/obj
OBJ_FOLDERS	:=

ISO_NAME	:= jos.iso
ISO_PATH	:= ${BIN_DIR}/${ISO_NAME}

# Compiled binaries, filled by the below includes
BINARIES	:=

# Include sub modules
include ./boot/Makefrag
# include ./kernel/Makefrag

# build all sub modules and the main binary
build: __init ${ISO_PATH}

${ISO_PATH}: ${BINARIES}
	cat $^ > $@

# Init building folders
__init:
	mkdir -p ${OBJ_FOLDERS}

# Cleaning targets
clean:
	${RM} -r ${OBJ_FOLDERS}

fclean:
	${RM} -r ${BIN_DIR}

re: fclean all
