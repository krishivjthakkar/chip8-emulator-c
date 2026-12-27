CC = clang
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Isrc
RAYLIB_CFLAGS = $(shell pkg-config --cflags raylib)
RAYLIB_LIBS = $(shell pkg-config --libs raylib)

chip8: chip8.o main.o
	$(CC) $^ -o $@ $(RAYLIB_LIBS)

main.o: src/main.c src/chip8.h 
	$(CC) $(CFLAGS) $(RAYLIB_CFLAGS) -c $< -o $@

chip8.o: src/chip8.c src/chip8.h
	$(CC) $(CFLAGS) -c $< -o $@

test.o: tests/test.c src/chip8.h
	$(CC) $(CFLAGS) -c $< -o $@

test_chip8: chip8.o test.o
	$(CC) $^ -o $@

test: test_chip8
	./test_chip8

run: chip8
	./chip8

clean:
	rm -f chip8 test_chip8 *.o

.PHONY: test run clean