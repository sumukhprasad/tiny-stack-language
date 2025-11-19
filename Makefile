CC = gcc
CFLAGS = -Wall -Wextra -O2

SRC = src/main.c src/file.c
OBJ = $(SRC:.c=.o)

all: tsl

tsl: $(OBJ)
	$(CC) $(OBJ) -o tsl

clean:
	rm -f src/*.o tsl