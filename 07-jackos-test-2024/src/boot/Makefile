AS	= nasm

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

$(BIN): $(SRC) disk.asm gdt.asm switch_pm.asm
	$(AS) $(ASFLAGS) -o $(BIN) $(SRC)
