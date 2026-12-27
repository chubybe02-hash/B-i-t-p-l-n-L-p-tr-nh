CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
SRC = main.c memory.c rotate.c io.c transform.c

pgm: $(SRC) pgm.h
	$(CC) $(CFLAGS) $(SRC) -o pgm

clean:
	rm -f pgm pgm.exe
