CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g -fsanitize=address,undefined

build/demo:main.c ring_buffer.c ring_buffer.h
		mkdir -p build
		$(CC) $(CFLAGS) main.c ring_buffer.c -o build/demo

.PHONY: run clean

run: build/demo
		./build/demo

clean:
		rm -rf build