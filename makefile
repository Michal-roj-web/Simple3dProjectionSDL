CC = gcc
CFLAGS = -lSDL2 -lm

DEPS = src/platform.h
OBJ = src/main.c src/platform.c

%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

render: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)