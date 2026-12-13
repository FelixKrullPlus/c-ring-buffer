CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g -fsanitize=address,undefined

build/demo:main.c ring_buffer.c ring_buffer.h
		mkdir -p build
		$(CC) $(CFLAGS) main.c ring_buffer.c -o build/demo

build/test: test_ring_buffer.c ring_buffer.c ring_buffer.h
	mkdir -p build
	$(CC) $(CFLAGS) test_ring_buffer.c ring_buffer.c -o build/test

.PHONY: run test clean

run: build/demo
		./build/demo

test: build/test
	./build/test

clean:
		rm -rf build
