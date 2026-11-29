# L20 的 Makefile —— 多级指针 / 函数指针 / const 指针
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect clean

all: ptr_advanced.out

ptr_advanced.out: ptr_advanced.c
	$(CC) $(CFLAGS) $< -o $@

run: ptr_advanced.out
	./ptr_advanced.out

inspect: ptr_advanced.out
	@echo "==================== 运行 ===================="
	./ptr_advanced.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
