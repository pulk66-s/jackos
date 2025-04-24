include ../../config.mk

SRC		:= io.c
OBJ		:= $(SRC:.c=.o)
TARGET	:= $(IO_PORT_DRIVER)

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
