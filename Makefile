.PHONY: clean

all: 
	gcc -c check.c -o check.o
	gcc src/main.c src/output.c -I./src/include -o ./out/main

check: check.c
	gcc -c check.c -o check.o

run: out
	./out/main
clean:
	rm check.o out/main
