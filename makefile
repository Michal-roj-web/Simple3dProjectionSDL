CC = gcc
WinCC = x86_64-w64-mingw32-gcc
CFLAGS = -L. -lSDL2 -lm

WebCC = emcc
WebFLAGS = -s USE_SDL=2

DEPS = src/platform.h
OBJ = src/main.c src/platform.c

%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

all: render win64/renderwin web/render.js

render: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)
web/render.js: $(OBJ)
	$(WebCC) -o $@ $^ $(WebFLAGS)

win64/renderwin: $(OBJ)
	$(WinCC) -o $@ $^ $(CFLAGS)