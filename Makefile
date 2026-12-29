CC = clang
CFLAGS = -std=c11 -Wall -Wextra -g -fsanitize=address

build/compilator: $(wildcard src/*.c src/*.h)
	mkdir -p build
	$(CC) $(CFLAGS) $(wildcard src/*.c) -o $@

test: build/compilator
	sh tests/run.sh

.PHONY: test
