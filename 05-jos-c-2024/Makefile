CC		= gcc
CFLAGS	= -W -Wall -Wextra -I./inc
SRC		= src/main.c	\
		src/files/read.c
OBJ		= $(SRC:.c=.o)
NAME	= jos

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

%.o: %.c
	$(CC) $< -c -o $@ $(CFLAGS)
