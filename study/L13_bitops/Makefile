# L13 的 Makefile —— 位运算
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect clean

all: bitops.out

bitops.out: bitops.c
	$(CC) $(CFLAGS) $< -o $@

run: bitops.out
	./bitops.out

inspect: bitops.out
	@echo "==================== 运行 ===================="
	./bitops.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
