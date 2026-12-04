include ./config.mk

all:
	mkdir -p $(BIN_FOLDER)/boot $(BIN_FOLDER)/kernel $(DRIVER_FOLDER) $(LIB_FOLDER)
	$(MAKE) -C lib/ all
	$(MAKE) -C drivers/ all
	$(MAKE) -C src/ all

clean:
	$(MAKE) -C lib/ clean
	$(MAKE) -C drivers/ clean
	$(MAKE) -C src/ clean

fclean: clean
	$(MAKE) -C lib/ fclean
	$(MAKE) -C drivers/ fclean
	$(MAKE) -C src/ fclean

re: fclean all

run: run_bios_boot

run_bios_boot: all
	$(QEMU) -drive format=raw,file=$(OS_IMG) $(QEMU_EXTRA)

.PHONY: all clean fclean re run run_bios_boot
