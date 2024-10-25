CC	= i686-elf-gcc
LD	= i686-elf-ld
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
OBJ		= $(C_SRC:.c=.o) $(ASM_SRC:.asm=.o)

BIN	= kernel.bin

CFLAGS		= -ffreestanding -I./
ASMFLAGS	= -f elf
LDFLAGS		= -Ttext 0x1000 --oformat binary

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
