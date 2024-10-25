CC	= i686-elf-gcc
LD	= i686-elf-ld
ASM	= nasm

C_SRC	= kernel.c			\
		drivers/vga/putc.c	\
		drivers/vga/puts.c

ASM_SRC	= entry_point.asm	\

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
