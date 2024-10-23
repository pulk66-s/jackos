CC		= gcc
CFLAGS	= -W -Wall -Wextra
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
