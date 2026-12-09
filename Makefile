CC      := gcc
CFLAGS  := -Wall -Wextra -Werror -std=c11 -g
SANFLAGS := -fsanitize=address,undefined

TARGET  := test_string
SRCS    := j_string.c test_string.c
HDRS    := j_string.h

.PHONY: all run valgrind clean

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(SANFLAGS) -I. $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

valgrind: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -I. $(SRCS) -o $(TARGET)_vg
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)_vg

clean:
	rm -f $(TARGET) $(TARGET)_vg
