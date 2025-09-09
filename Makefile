CFLAGS ?= -O2 -g
CFLAGS += -std=gnu99
CC += -m32 -no-pie -fno-pie
LDLIBS = -lm
.PHONY: all

all: integral

integral.o: integral.c
	$(CC) $(CFLAGS) -o integral.o -c integral.c $(LDLIBS)

funcs.o: funcs.asm
	nasm -f elf32 funcs.asm -o funcs.o

tests.o: tests.c
	$(CC) $(CFLAGS) -o tests.o -c tests.c $(LDLIBS)

integral: integral.o funcs.o
	$(CC) $(CFLAGS) -o integral integral.o funcs.o $(LDLIBS)

build-test: integral.o tests.o
	$(CC) $(CFLAGS) -o test integral.o tests.o $(LDLIBS)

test: build-test
	./test --test-root 1:2:1.2:1.3:0.0001:1.7
	./test --test-root 3:2:0.6:0.7:0.0001:1.5
	./test --test-root 1:3:-2.6:-2.4:0.0001:0.6
	./test --test-integral 1:3.0:5.0:0.0001:-1.27
	./test --test-integral 2:3.0:5.0:0.0001:29.0
	./test --test-integral 3:0.0:1.0:0.0001:0.632120562

clean:
	rm -f *.o integral test