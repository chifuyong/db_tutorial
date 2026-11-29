# L10 的 Makefile —— IEEE-754 浮点
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0
LDLIBS  := -lm

.PHONY: all run inspect clean

all: floats.out

floats.out: floats.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

run: floats.out
	./floats.out

inspect: floats.out
	@echo "==================== file ===================="
	LC_ALL=C file floats.out
	@echo "==================== 运行 ===================="
	./floats.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
