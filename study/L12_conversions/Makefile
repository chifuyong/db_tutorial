# L12 的 Makefile —— 类型转换与对齐
CC      := gcc
# 本课故意演示“有符号/无符号比较”，用 -Wno-sign-compare 关掉该特定警告，
# 否则 -Wextra 会警告 a < b（详见 README 的“坑”一节）。
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -Wno-sign-compare -g -O0

.PHONY: all run inspect clean

all: conversions.out

conversions.out: conversions.c
	$(CC) $(CFLAGS) $< -o $@

run: conversions.out
	./conversions.out

inspect: conversions.out
	@echo "==================== 运行 ===================="
	./conversions.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
