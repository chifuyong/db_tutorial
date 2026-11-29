# L09 的 Makefile —— 整数的内存真相
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0
# UndefinedBehaviorSanitizer：捕获有符号溢出等 UB
UBSAN   := -fsanitize=undefined -fno-sanitize-recover=all

.PHONY: all run inspect clean

all: integers.out overflow_ubsan.out

integers.out: integers.c
	$(CC) $(CFLAGS) $< -o $@

overflow_ubsan.out: overflow.c
	$(CC) $(CFLAGS) $(UBSAN) $< -o $@

run: all
	@echo "==================== integers ===================="
	./integers.out
	@echo "==================== 有符号溢出（预期被 UBSan 中止） ===================="
	-./overflow_ubsan.out

inspect: integers.out overflow_ubsan.out
	@echo "==================== file ===================="
	LC_ALL=C file integers.out
	@echo "==================== UBSan 编译选项 ===================="
	@echo "overflow_ubsan.out 使用: $(UBSAN)"
	@echo "==================== 运行 integers ===================="
	./integers.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
