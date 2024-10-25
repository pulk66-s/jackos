AS	= nasm
LD	= i686-elf-ld

SRC	= boot.asm
OBJ	= $(SRC:.asm=.o)

BIN	= boot.bin

LDFLAGS	=
ASFLAGS	= -f bin

all: $(BIN)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(BIN)

$(BIN):
	$(AS) $(ASFLAGS) -o $(BIN) $(SRC)
