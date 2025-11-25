CC=gcc
CFLAGS=-Iinclude -Wall -Wextra -std=c11
SRC=src/main.c src/queue.c src/stack.c
OBJ=$(SRC:.c=.o)
BIN=bin/tetris_stack

all: $(BIN)

$(BIN): $(SRC)
	mkdir -p bin
	$(CC) $(CFLAGS) -o $(BIN) $(SRC)

clean:
	rm -f $(BIN) $(OBJ)
