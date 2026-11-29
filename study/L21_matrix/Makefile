# L21 的 Makefile —— 二维数组
CC      := gcc
# 本课故意演示“对数组形参做 sizeof”，关掉这个特定警告
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -Wno-sizeof-array-argument -g -O0

.PHONY: all run inspect clean

all: matrix.out

matrix.out: matrix.c
	$(CC) $(CFLAGS) $< -o $@

run: matrix.out
	./matrix.out

inspect: matrix.out
	@echo "==================== 运行 ===================="
	./matrix.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
