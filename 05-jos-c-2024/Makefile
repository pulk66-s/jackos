ifndef DEBUG
DEBUG = 0
endif

CC		= gcc

DEBUG_FLAGS	= -g3 -fsanitize=address
CFLAGS		= -W -Wall -Wextra -I./inc

ifeq ($(DEBUG), 1)
CFLAGS += $(DEBUG_FLAGS)
endif

SRC		= src/main.c				\
		src/files/read.c			\
		src/front/run.c				\
		src/interpreter/launch.c	\
		src/front/parser/number.c	\
		src/front/parser/code.c		\
		src/front/parser/binop.c	\
		src/front/parser/expr.c		\
		src/front/parser/value.c	\
		src/front/parser/logic.c	\
		src/front/parser/node.c		\
		src/front/parser/string.c	\
		src/calc/code.c				\
		src/calc/binop.c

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

testing:
	$(MAKE) -C tests
