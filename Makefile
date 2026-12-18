CC = gcc
CFLAGS = -Wall -Iinclude $(shell sdl2-config --cflags)
LDFLAGS = $(shell sdl2-config --libs) -lSDL2_ttf

SRC = src/main.c src/world.c src/graphics.c src/sdl2-light.c src/sdl2-ttf-light.c
OBJ = $(SRC:.c=.o)

all: spacecorridor

spacecorridor: $(OBJ)
	@$(CC) -o $@ $^ $(LDFLAGS)

src/%.o: src/%.c
	@$(CC) $(CFLAGS) -c -o $@ $<

clean:
	@rm -f src/*.o spacecorridor

