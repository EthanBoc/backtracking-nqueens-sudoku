CC = gcc
CFLAGS = -Wall -Wextra -O2

all: queens sudoku

queens: queens.c
	$(CC) $(CFLAGS) -o queens queens.c

sudoku: sudoku.c
	$(CC) $(CFLAGS) -o sudoku sudoku.c

clean:
	rm -f queens sudoku

.PHONY: all clean
