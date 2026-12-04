include ../config.mk

all:
	$(MAKE) -C boot/ all
	$(MAKE) -C kernel/ all

	dd if=$(BIOS_BOOT_BIN) of=$(OS_IMG) count=1
	dd if=$(KERNEL32BIN) of=$(OS_IMG) seek=1
	truncate -s 1M $(OS_IMG)


.PHONY: all clean fclean re

clean:
	$(MAKE) -C boot/ clean
	$(MAKE) -C kernel/ clean

fclean: clean
	$(MAKE) -C boot/ fclean
	$(MAKE) -C kernel/ fclean

	$(RM) $(OS_IMG)

re: fclean all
