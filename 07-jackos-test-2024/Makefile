BIN		= myos.bin
ISO		= $(BIN:.bin=.iso)

all: $(ISO)

$(ISO): _boot _kernel
	dd if=src/boot/boot.bin >> $@
	dd if=src/kernel/kernel.bin >> $@
	dd if=/dev/zero bs=1048576 count=16 >> $@

_kernel:
	make -C src/kernel all

_boot:
	make -C src/boot

fclean:
	make -C src/boot fclean
	make -C src/kernel fclean
	$(RM) $(BIN) $(ISO)

re: fclean all

run_qemu:
	qemu-system-x86_64 -d int -no-reboot $(ISO)
