CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -O2 -Iinclude $(shell sdl2-config --cflags)
LDFLAGS = $(shell sdl2-config --libs) -lSDL2_ttf -lm

SRC = src/main.c src/world.c src/graphics.c src/sdl2-light.c src/sdl2-ttf-light.c src/sound.c
OBJ = $(SRC:.c=.o)
DEPS = $(OBJ:.o=.d)
TEST_BIN = tests/test_world

all: spacecorridor

spacecorridor: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

-include $(DEPS)

$(TEST_BIN): tests/test_world.c src/world.c include/world.h include/constants.h
	$(CC) $(CFLAGS) -o $@ tests/test_world.c src/world.c -lm

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -f src/*.o src/*.d $(TEST_BIN) spacecorridor spacecorridor.exe

.PHONY: all test clean
