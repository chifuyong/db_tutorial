# L28 的 Makefile —— 预处理进阶
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run expand inspect clean

all: xmacro.out

xmacro.out: xmacro.c
	$(CC) $(CFLAGS) $< -o $@

run: xmacro.out
	./xmacro.out

# 只看本文件生成的代码（-P 去掉行号；用 grep 过滤出我们关心的几行）
expand: xmacro.c
	@$(CC) $(CFLAGS) -E -P xmacro.c | LC_ALL=C grep -nE 'COLOR_|color_name|FAIL|__LINE__' | head -20 || true

inspect: xmacro.out expand
	@echo "==================== 运行 ===================="
	./xmacro.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
