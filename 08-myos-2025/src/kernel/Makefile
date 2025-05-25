include ../../config.mk

K32_ENTRY_POINT		:= k32/entry_point.asm
K32_ENTRY_POINT_OBJ	:= k32/entry_point.o
K32_SRC				:= k32/kmain.c	\
					k32/tty/init.c

K32_SRC_OBJ			:= $(K32_SRC:.c=.o)

LIBS				:= $(STRING_LIB_NAME) $(VGA_LIB_NAME) $(PS2_LIB_NAME) $(IO_PORT_LIB_NAME)
LIBS_FLAGS			:= $(foreach lib,$(LIBS),-l$(notdir $(lib:.a=)))

all: $(KERNEL32BIN)

$(KERNEL32BIN): $(KERNEL32ELF)
	objcopy -O binary $< $@

$(KERNEL32ELF): $(K32_ENTRY_POINT_OBJ) $(K32_SRC_OBJ)
	$(LD) -m elf_i386 -Ttext 0x100000 -o $@ $^ $(LIB_PATH) $(LIBS_FLAGS)

$(K32_ENTRY_POINT_OBJ): $(K32_ENTRY_POINT)
	$(AS) -f elf32 -o $@ $<

clean:
	$(RM) $(K32_ENTRY_POINT_OBJ) $(K32_SRC_OBJ)

fclean: clean
	$(RM) $(KERNEL32ELF)
	$(RM) $(KERNEL32BIN)

re: fclean all

%.o: %.c
	$(CC) $(CFLAGS) -m32 -ffreestanding -c -o $@ $<
