BIN		= myos.bin
IMG		= $(BIN:.bin=.img)

CROSS	?= i686-elf-
QEMU	?= qemu-system-i386
QEMU_EXTRA ?=

all: $(IMG)

# Raw disk image: boot sector, then the kernel from sector 2, padded to 16 MiB
# (the boot sector reads 31 sectors, so the kernel must stay under 15.5 KiB)
$(IMG): _boot _kernel
	cat src/boot/boot.bin src/kernel/kernel.bin > $@
	truncate -s 16M $@

_kernel:
	$(MAKE) -C src/kernel all CROSS=$(CROSS)

_boot:
	$(MAKE) -C src/boot

clean:
	$(MAKE) -C src/boot clean
	$(MAKE) -C src/kernel clean

fclean:
	$(MAKE) -C src/boot fclean
	$(MAKE) -C src/kernel fclean
	$(RM) $(BIN) $(IMG)

re: fclean all

run: $(IMG)
	$(QEMU) -drive format=raw,file=$(IMG) $(QEMU_EXTRA)

# Same, logging every interrupt and stopping on a triple fault
run_qemu: $(IMG)
	$(QEMU) -drive format=raw,file=$(IMG) -d int -no-reboot $(QEMU_EXTRA)

.PHONY: all _boot _kernel clean fclean re run run_qemu
