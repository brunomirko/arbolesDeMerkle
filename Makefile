CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g -O0
TARGET = merkle.exe
SRCS = main.c merkle.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TARGET)
	./$(TARGET)

valgrind: $(TARGET)
	valgrind --leak-check=full --error-exitcode=1 ./$(TARGET)

ifeq ($(OS), Windows_NT)
clean:
	cmd /c del /Q $(OBJS) $(TARGET)
else
clean:
	rm -f $(OBJS) $(TARGET)
endif

.PHONY: all test valgrind clean