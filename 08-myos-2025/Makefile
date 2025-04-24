include ./config.mk

all:
	make -C lib/ all
	make -C drivers/ all
	make -C src/ all

clean:
	make -C lib/ clean
	make -C drivers/ clean
	make -C src/ clean

fclean: clean
	make -C lib/ fclean
	make -C drivers/ fclean
	make -C src/ fclean

re: fclean all

run_bios_boot:
	$(QEMU) $(OS_IMG)
