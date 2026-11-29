# T06 的 Makefile —— Sanitizer 与静态分析
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0
SAN     := -fsanitize=address,undefined -fno-omit-frame-pointer

.PHONY: all run asan analyzer inspect clean

all: bugs.out bugs_asan.out analyzer.out

bugs.out: bugs.c
	$(CC) $(CFLAGS) -Wno-use-after-free $< -o $@

bugs_asan.out: bugs.c
	$(CC) $(CFLAGS) -Wno-use-after-free $(SAN) $< -o $@

analyzer.out: analyzer.c
	$(CC) $(CFLAGS) -Wno-use-after-free $< -o $@

run: bugs.out
	-./bugs.out oob

# 逐个触发，收集 ASan/UBSan 摘要
asan: bugs_asan.out
	@for t in oob uaf leak overflow shift; do \
		echo "===== $$t ====="; \
		ASAN_OPTIONS=detect_leaks=1 ./bugs_asan.out $$t 2>&1 \
			| LC_ALL=C grep -E 'ERROR: AddressSanitizer|runtime error|SUMMARY:' | head -2; \
	done

# GCC 静态分析（不运行程序）
analyzer: analyzer.c
	@echo "== gcc -fanalyzer -c analyzer.c（预期有警告）=="
	-@$(CC) $(CFLAGS) -fanalyzer -c analyzer.c -o /dev/null 2>&1 | LC_ALL=C grep -E 'warning:|use after|NULL|use-after' | head -12

inspect: all
	@echo "==================== ASan/UBSan ===================="
	-$(MAKE) --no-print-directory asan
	@echo "==================== -fanalyzer ===================="
	-$(MAKE) --no-print-directory analyzer

clean:
	rm -f *.out *.o *.i *.s *.a
