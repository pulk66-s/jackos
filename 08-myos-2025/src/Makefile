include ../config.mk

all:
	make -C boot/ all
	make -C kernel/ all

	dd if=$(BIOS_BOOT_BIN) of=$(OS_IMG) count=1
	dd if=$(KERNEL32BIN) of=$(OS_IMG) seek=1


.PHONY: all clean fclean re

clean:
	make -C boot/ clean
	make -C kernel/ clean

fclean: clean
	make -C boot/ fclean
	make -C kernel/ fclean

	$(RM) $(OS_IMG)

re: fclean all
