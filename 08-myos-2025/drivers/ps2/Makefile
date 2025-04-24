include ../../config.mk

SRC		:= keyboard.c
OBJ		:= $(SRC:.c=.o)
TARGET	:= $(PS2_DRIVER)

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
