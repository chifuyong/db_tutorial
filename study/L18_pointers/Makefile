# L18 的 Makefile —— 指针基础
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect clean

all: pointers.out

pointers.out: pointers.c
	$(CC) $(CFLAGS) $< -o $@

run: pointers.out
	./pointers.out

inspect: pointers.out
	@echo "==================== 运行 ===================="
	./pointers.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
