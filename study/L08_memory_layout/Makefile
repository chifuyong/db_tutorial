# L08 的 Makefile —— 完整进程内存布局
CC      := gcc
# -fno-pie -no-pie：生成非 PIE 可执行文件，.text/.data/.bss 地址固定，便于观察
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0 -fno-pie -no-pie

.PHONY: all run stack heap aslr inspect clean

all: memory_layout.out stack_direction.out heap_direction.out

memory_layout.out: memory_layout.c
	$(CC) $(CFLAGS) $< -o $@

stack_direction.out: stack_direction.c
	$(CC) $(CFLAGS) $< -o $@

heap_direction.out: heap_direction.c
	$(CC) $(CFLAGS) $< -o $@

run: memory_layout.out
	./memory_layout.out

stack: stack_direction.out
	@echo "===== 调用越深，地址越小 -> 栈向低地址生长 ====="
	./stack_direction.out

heap: heap_direction.out
	@echo "===== 连续 malloc，地址递增 -> 堆向高地址生长 ====="
	./heap_direction.out

# 连续运行两次，对比：栈/堆地址每次不同（ASLR），而 .text/.data/.bss 固定
aslr: memory_layout.out
	@echo "===== 第 1 次 ====="
	@./memory_layout.out | LC_ALL=C grep -E '^(&local|heap|&g_init|&g_zero)'
	@echo "===== 第 2 次 ====="
	@./memory_layout.out | LC_ALL=C grep -E '^(&local|heap|&g_init|&g_zero)'

inspect: all
	@echo "==================== size（text/data/bss） ===================="
	LC_ALL=C size memory_layout.out
	@echo "==================== objdump -h（各节 VMA） ===================="
	LC_ALL=C objdump -h memory_layout.out
	@echo "==================== 运行 memory_layout ===================="
	./memory_layout.out
	@echo "==================== 栈生长方向 ===================="
	./stack_direction.out
	@echo "==================== 堆生长方向 ===================="
	./heap_direction.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
