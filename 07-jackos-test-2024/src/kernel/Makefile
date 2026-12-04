CROSS	?= i686-elf-
CC	= $(CROSS)gcc
LD	= $(CROSS)ld
ASM	= nasm

C_SRC	= kernel.c	\
		interrupts/idt.c	\
		interrupts/isr.c	\
		interrupts/pic.c	\
		interrupts/port.c	\
		interrupts/timer.c	\
		drivers/vga/putc.c	\
		drivers/vga/puts.c	\
		drivers/ps2/keyboard/keyboard.c

ASM_SRC	= entry_point.asm	\
		interrupts/interrupts.asm
# entry_point.o first: the boot sector jumps to the start of kernel.bin
OBJ		= $(ASM_SRC:.asm=.o) $(C_SRC:.c=.o)

BIN	= kernel.bin

CFLAGS		= -ffreestanding -I./
ASMFLAGS	= -f elf
# -N: no page alignment between sections, keeps the flat binary small
LDFLAGS		= -N -Ttext 0x1000 --oformat binary

all: $(BIN)

$(BIN): $(OBJ)
	$(LD) $(LDFLAGS) $(OBJ) -o $(BIN)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(BIN)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.asm
	$(ASM) $(ASMFLAGS) $< -o $@
