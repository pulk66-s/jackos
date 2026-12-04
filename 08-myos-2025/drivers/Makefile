include ../config.mk

all:
	$(MAKE) -C io_port/ all
	$(MAKE) -C vga/ all
	$(MAKE) -C ps2/ all

clean:
	$(MAKE) -C io_port/ clean
	$(MAKE) -C vga/ clean
	$(MAKE) -C ps2/ clean

fclean: clean
	$(MAKE) -C io_port/ fclean
	$(MAKE) -C vga/ fclean
	$(MAKE) -C ps2/ fclean

re: fclean all

