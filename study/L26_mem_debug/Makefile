# L26 的 Makefile —— 内存调试（gdb + ASan/UBSan）
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0
SAN     := -fsanitize=address,undefined -fno-omit-frame-pointer

.PHONY: all run asan gdb inspect clean

all: debug_demo.out debug_demo_asan.out

# 不带 Sanitizer：留给 gdb 单步观察
debug_demo.out: debug_demo.c
	$(CC) $(CFLAGS) -Wno-use-after-free $< -o $@

# 带 ASan + UBSan：运行时精准报错
debug_demo_asan.out: debug_demo.c
	$(CC) $(CFLAGS) -Wno-use-after-free $(SAN) $< -o $@

run: debug_demo.out
	-./debug_demo.out oob

# 依次触发，收集 ASan/UBSan 摘要
asan: debug_demo_asan.out
	@for t in oob null uaf leak; do \
		echo "===== $$t ====="; \
		ASAN_OPTIONS=detect_leaks=1 ./debug_demo_asan.out $$t 2>&1 \
			| LC_ALL=C grep -E 'ERROR: AddressSanitizer|runtime error|SUMMARY:' | head -3; \
	done

# gdb 批处理：在 sum_array 的循环里下条件断点，停在越界那一次
gdb: debug_demo.out
	gdb -q -batch \
		-ex 'set pagination off' \
		-ex 'set confirm off' \
		-ex 'break debug_demo.c:27 if i == n' \
		-ex 'run oob' \
		-ex 'echo \n===== bt =====\n' -ex 'bt' \
		-ex 'echo \n===== info args =====\n' -ex 'info args' \
		-ex 'echo \n===== info locals =====\n' -ex 'info locals' \
		-ex 'echo \n===== a[0..3] =====\n' -ex 'print a[0]@4' \
		-ex 'echo \n===== a[n]（越界读）=====\n' -ex 'print a[n]' \
		-ex 'x/4dw a' \
		./debug_demo.out

inspect: debug_demo.out debug_demo_asan.out
	@echo "==================== gdb 观察越界 ===================="
	$(MAKE) --no-print-directory gdb
	@echo "==================== Sanitizer 摘要 ===================="
	@for t in oob null uaf leak; do \
		echo "--- $$t ---"; \
		ASAN_OPTIONS=detect_leaks=1 ./debug_demo_asan.out $$t 2>&1 \
			| LC_ALL=C grep -E 'ERROR: AddressSanitizer|runtime error|SUMMARY:' | head -2; \
	done

clean:
	rm -f *.out *.o *.i *.s *.a a.out
