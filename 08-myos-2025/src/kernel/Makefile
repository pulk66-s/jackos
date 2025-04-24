include ../../config.mk

K32_ENTRY_POINT		:= k32/entry_point.asm
K32_ENTRY_POINT_OBJ	:= k32/entry_point.o
K32_SRC				:= k32/kmain.c						\
					$(ABS_PATH)/drivers/vga/print.c		\
					$(ABS_PATH)/drivers/vga/cursor.c	\
					$(ABS_PATH)/drivers/io_port/io.c	\
					$(ABS_PATH)/drivers/ps2/keyboard.c	\
					k32/tty/init.c

K32_SRC_OBJ			:= $(K32_SRC:.c=.o)

all: $(KERNEL32BIN)

$(KERNEL32BIN): $(KERNEL32ELF)
	objcopy -O binary $< $@

$(KERNEL32ELF): $(K32_ENTRY_POINT_OBJ) $(K32_SRC_OBJ) $(STRING_LIB)
	$(LD) -m elf_i386 -Ttext 0x100000 -o $@ $^ -L$(LIB_FOLDER) -l$(STRING_LIB_NAME)

$(K32_ENTRY_POINT_OBJ): $(K32_ENTRY_POINT)
	$(AS) -f elf32 -o $@ $<

$(K32_SRC_OBJ): %.o: %.c
	$(CC) -m32 -ffreestanding -I $(ABS_PATH)/inc -c -o $@ $<

clean:
	$(RM) $(K32_ENTRY_POINT_OBJ) $(K32_SRC_OBJ)

fclean: clean
	$(RM) $(KERNEL32ELF)
	$(RM) $(KERNEL32BIN)

re: fclean all

%.o: %.c
	$(CC) -m32 -ffreestanding -I $(ABS_PATH)/inc -c -o $@ $<
