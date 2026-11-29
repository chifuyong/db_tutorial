# L25 的 Makefile —— 动态内存与堆
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0
ASAN    := -fsanitize=address -fno-omit-frame-pointer

.PHONY: all run bugs-uaf bugs-overflow bugs-double_free bugs-leak bugs inspect clean

all: heap.out heap_bugs_asan.out

heap.out: heap.c
	$(CC) $(CFLAGS) $< -o $@

# 本文件故意制造 UAF/重复 free，关掉编译器的“事后诸葛亮”警告，
# 让错误留到运行时由 AddressSanitizer 抓出来
heap_bugs_asan.out: bugs.c
	$(CC) $(CFLAGS) -Wno-use-after-free $(ASAN) $< -o $@

run: heap.out
	./heap.out

# 每个错误单独跑，前面的 - 让 make 不因 ASan 退出码非 0 而中断
bugs-uaf: heap_bugs_asan.out
	-./heap_bugs_asan.out uaf
bugs-overflow: heap_bugs_asan.out
	-./heap_bugs_asan.out overflow
bugs-double_free: heap_bugs_asan.out
	-./heap_bugs_asan.out double_free
bugs-leak: heap_bugs_asan.out
	-ASAN_OPTIONS=detect_leaks=1 ./heap_bugs_asan.out leak

bugs: bugs-uaf bugs-overflow bugs-double_free bugs-leak

inspect: heap.out heap_bugs_asan.out
	@echo "==================== 正常堆示例 ===================="
	./heap.out
	@echo "==================== ASan 错误摘要 ===================="
	@for t in uaf overflow double_free leak; do \
		echo "--- $$t ---"; \
		ASAN_OPTIONS=detect_leaks=1 ./heap_bugs_asan.out $$t 2>&1 \
			| LC_ALL=C grep -E 'ERROR: AddressSanitizer|SUMMARY:' | head -2; \
	done

clean:
	rm -f *.out *.o *.i *.s *.a a.out
