CC = gcc
CFLAGS = -Wall -std=c11
BIN = intro

all: $(BIN)

$(BIN): intro.c
	$(CC) $(CFLAGS) intro.c -o $(BIN)

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(BIN)
