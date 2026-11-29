# L17 的 Makefile —— 递归与栈溢出
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run overflow overflow_asan asm inspect clean

all: recursion.out stack_overflow.out stack_overflow_asan.out

recursion.out: recursion.c
	$(CC) $(CFLAGS) $< -o $@

recursion_O2.s: recursion.c
	$(CC) -std=c11 -O2 -fno-asynchronous-unwind-tables -S -masm=intel $< -o $@

asm: recursion_O2.s

# 普通版：会因栈溢出崩溃
stack_overflow.out: stack_overflow.c
	$(CC) $(CFLAGS) -Wno-infinite-recursion $< -o $@

# AddressSanitizer 版：能给出“stack-overflow”诊断
stack_overflow_asan.out: stack_overflow.c
	$(CC) $(CFLAGS) -Wno-infinite-recursion -fsanitize=address -fno-omit-frame-pointer $< -o $@

run: recursion.out
	./recursion.out

# 把栈限制成 1MB，快速触发崩溃
overflow: stack_overflow.out
	@echo "当前栈上限（默认）：$$(ulimit -s) KB"
	@echo "下面把栈限制为 1024 KB 再运行："
	-@bash -c 'ulimit -s 1024; ./stack_overflow.out'; echo "exit=$$?"

overflow_asan: stack_overflow_asan.out
	-./stack_overflow_asan.out

inspect: recursion.out stack_overflow_asan.out recursion_O2.s
	@echo "==================== 运行递归示例 ===================="
	./recursion.out
	@echo "==================== -O2 下 sum_tail 是否变成循环 ===================="
	@sed -n '/^sum_tail:/,/\.size/p' recursion_O2.s
	@echo "==================== ASan 抓栈溢出（只截取关键行）===================="
	-./stack_overflow_asan.out 2>&1 | LC_ALL=C grep -E 'ERROR|stack-overflow|SUMMARY|#[0-9]+ ' | head -20

clean:
	rm -f *.out *.o *.i *.s *.a a.out
