# L19 的 Makefile —— 数组与指针
CC      := gcc
# 本课刻意演示“对数组形参做 sizeof”，用 -Wno-sizeof-array-argument 关掉该警告
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -Wno-sizeof-array-argument -g -O0

.PHONY: all run inspect clean

all: array_ptr.out

array_ptr.out: array_ptr.c
	$(CC) $(CFLAGS) $< -o $@

run: array_ptr.out
	./array_ptr.out

inspect: array_ptr.out
	@echo "==================== 运行 ===================="
	./array_ptr.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
