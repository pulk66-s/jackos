include ../../config.mk

BOOT_SRC	:= boot_sector.asm

all: $(BIOS_BOOT_BIN)

clean:

fclean: clean
	$(RM) $(BIOS_BOOT_BIN)

re: fclean all

$(BIOS_BOOT_BIN): $(BOOT_SRC)
	$(AS) -i$(ABS_PATH) -f bin $(BOOT_SRC) -o $@
