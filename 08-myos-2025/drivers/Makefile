include ../config.mk

all:
	make -C io_port/ all
	make -C vga/ all
	make -C ps2/ all

clean:
	make -C io_port/ clean
	make -C vga/ clean
	make -C ps2/ clean

fclean: clean
	make -C io_port/ fclean
	make -C vga/ fclean
	make -C ps2/ fclean

re: fclean all

