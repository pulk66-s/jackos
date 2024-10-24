CC		= i686-elf-gcc
CFLAGS	= -std=gnu99 -ffreestanding -O2 -W -Wall -Wextra
SRC		= ./kernel.c
OBJ		= $(SRC:.c=.o)
NAME	= kernel.bin

all: $(NAME)

$(NAME): $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all
