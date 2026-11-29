# L02 的 Makefile —— 预处理演示
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect expand clean

all: preprocess.out macros_pitfall.out

preprocess.out: preprocess.c config.h
	$(CC) $(CFLAGS) preprocess.c -o $@

macros_pitfall.out: macros_pitfall.c
	$(CC) $(CFLAGS) macros_pitfall.c -o $@

# 生成预处理结果 .i（含 stdio.h 的完整展开，文件很大）
preprocess.i: preprocess.c config.h
	$(CC) $(CFLAGS) -E preprocess.c -o $@

# 用 -P 去掉行号标记，干净地看宏展开
expand: expand.c
	@echo "===== expand.c 原文 ====="
	@cat expand.c
	@echo "===== gcc -E -P expand.c 展开后 ====="
	@$(CC) -E -P expand.c

run: all
	@echo "===== preprocess.out ====="
	./preprocess.out
	@echo "===== macros_pitfall.out ====="
	./macros_pitfall.out

inspect: preprocess.i expand
	@echo "===== 行数对比：源码 vs 预处理后 ====="
	wc -l preprocess.c preprocess.i

clean:
	rm -f *.out *.o *.i *.s a.out
