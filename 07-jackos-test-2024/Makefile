CC		= gcc
CFLAGS	= -T linker.ld -ffreestanding -O2 -nostdlib -lgcc
NAME	= myos.bin

BOOT_OBJ	= $(shell find boot/ -maxdepth 1 -type f -regex ".*\.o")
# SRC_OBJ		= $(shell find kernel/ -maxdepth 1 -type f -regex ".*\.o")
SRC_OBJ		=

all: boot kernel
	$(CC) $(CFLAGS) -o $(NAME) $(BOOT_OBJ) $(SRC_OBJ)

kernel:
	make -C kernel all

boot:
	make -C boot

fclean:
	make -C boot fclean
	make -C kernel fclean

re: fclean all

run_qemu:
	qemu-system-x86_64 ./myos.bin
