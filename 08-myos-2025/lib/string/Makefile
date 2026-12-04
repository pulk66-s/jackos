include ../../config.mk

SRC     := strlen.c	\
		strcmp.c	\
		strncmp.c	\
		strrev.c
OBJ     := $(SRC:.c=.o)
TARGET  := $(STRING_LIB)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(AR) rcs $@ $^

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(TARGET)

re: fclean all

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
