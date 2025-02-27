.PHONY: clean
all: code
	$(MAKE) -C code fibo
	$(MAKE) -C code main
	gcc code/main.o code/fibo.o -o fibo

clean: 
	$(MAKE) -C code clean 
