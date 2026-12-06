CC = gcc
CFLAGS = -Wall -Wextra

all: main

main: main.c huffman.c huffman.h
	$(CC) $(CFLAGS) main.c huffman.c -o main

clean:
	rm -f main main.exe
