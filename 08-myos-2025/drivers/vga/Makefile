include ../../config.mk

SRC		:= cursor.c	\
		print.c
OBJ		:= $(SRC:.c=.o)
TARGET	:= $(VGA_DRIVER)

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
