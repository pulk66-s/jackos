CC		= i686-elf-gcc
CFLAGS	= -T linker.ld -ffreestanding -O2 -nostdlib -lgcc
NAME	= myos.bin

BOOT_OBJ	= $(shell find boot/ -maxdepth 1 -type f -regex ".*\.o")
SRC_OBJ		= $(shell find kernel/ -maxdepth 1 -type f -regex ".*\.o")

all: _boot _kernel
	$(CC) $(CFLAGS) -o $(NAME) $(BOOT_OBJ) $(SRC_OBJ)

_kernel:
	make -C kernel all

_boot:
	make -C boot

fclean:
	make -C boot fclean
	make -C kernel fclean

re: fclean all

run_qemu:
	qemu-system-i386 -kernel ./myos.bin
