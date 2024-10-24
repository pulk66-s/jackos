AS		= i686-elf-as
ASFLAGS	= 
SRC		= ./boot.S
OBJ		= $(SRC:.S=.o)
NAME	= ./boot.bin

all: $(NAME)

$(NAME): $(OBJ)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

%.o: %.S
	$(AS) $(ASFLAGS) -o $@ $<
