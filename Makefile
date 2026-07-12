CC=c++
CFLAGS=-std=c++17 -Wall -Wextra -pedantic

all: build/csv2md

build/csv2md: src/main.cpp
	mkdir -p build
	$(CC) $(CFLAGS) -o build/csv2md src/main.cpp

clean:
	rm -Rf build

.PHONY: all clean
