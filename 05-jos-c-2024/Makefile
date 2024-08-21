ifndef DEBUG
DEBUG = 0
endif

ifndef VALGRIND
VALGRIND = 0
endif

CC		= gcc

DEBUG_FLAGS	= -g3
CFLAGS		= -W -Wall -Wextra -I./inc

ifeq ($(DEBUG), 1)
CFLAGS += $(DEBUG_FLAGS)
ifeq ($(VALGRIND), 0)
CFLAGS += -fsanitize=address
endif
endif

SRC		= src/main.c						\
		src/files/read.c					\
		src/front/run.c						\
		src/interpreter/launch.c			\
		src/front/parser/number.c			\
		src/front/parser/code.c				\
		src/front/parser/binop.c			\
		src/front/parser/expr.c				\
		src/front/parser/value.c			\
		src/front/parser/logic.c			\
		src/front/parser/node.c				\
		src/front/parser/string.c			\
		src/front/parser/function.c			\
		src/front/parser/identifier.c		\
		src/front/parser/type.c				\
		src/front/parser/char.c				\
		src/front/parser/variable.c			\
		src/front/parser/return.c			\
		src/front/parser/keyword.c			\
		src/front/parser/function_call.c	\
		src/calc/code.c						\
		src/calc/binop.c					\
		src/calc/number.c					\
		src/calc/variable_decl.c			\
		src/calc/env/variables.c			\
		src/calc/env/callables.c			\
		src/calc/env.c						\
		src/calc/type.c						\
		src/calc/identifier.c				\
		src/calc/function.c					\
		src/calc/function_call.c			\
		src/calc/return.c					\
		src/calc/env/result.c				\
		src/debug/print.c					\
		src/global/env.c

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
