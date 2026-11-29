# T05 的 Makefile —— 崩溃现场与 core dump
CC      := gcc
# -no-pie 让地址固定，便于 addr2line 演示
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0 -fno-pie -no-pie -fno-omit-frame-pointer

.PHONY: all run gcore core addr2line inspect clean

all: crash.out

crash.out: crash.c
	$(CC) $(CFLAGS) $< -o $@

run: crash.out
	-./crash.out null

# 用 gdb 捕获 SIGSEGV，查看现场，并手动生成 core 文件
gcore: crash.out
	gdb -q -batch \
		-ex 'set pagination off' \
		-ex 'set debuginfod enabled off' \
		-ex 'run null' \
		-ex 'echo \n===== 崩溃后 bt =====\n' -ex 'bt' \
		-ex 'echo \n===== 寄存器 =====\n' -ex 'info registers rip rsp rbp' \
		-ex 'echo \n===== 出错指令 =====\n' -ex 'x/i $$pc' \
		-ex 'echo \n===== 源码位置 =====\n' -ex 'list' \
		-ex 'generate-core-file crash.core' \
		--args ./crash.out null

# 读取刚才生成的 core 文件（相当于事后分析）
core: crash.out crash.core
	gdb -q -batch \
		-ex 'set pagination off' \
		-ex 'set debuginfod enabled off' \
		-ex 'echo \n===== 从 core 恢复调用栈 =====\n' -ex 'bt' \
		-ex 'echo \n===== 崩溃点寄存器 =====\n' -ex 'info registers rip' \
		./crash.out crash.core

# addr2line：把地址翻译成 文件:行
addr2line: crash.out
	@addr=$$(LC_ALL=C nm crash.out | LC_ALL=C awk '/ crash_null/{print "0x"$$1}'); \
	echo "crash_null 起始地址 = $$addr"; \
	addr2line -e crash.out -f -C "$$addr"

inspect: crash.out
	@echo "==================== 普通运行（会崩溃）===================="
	-./crash.out null
	@echo "==================== gdb 捕获 SIGSEGV + 生成 core ===================="
	-$(MAKE) --no-print-directory gcore
	@echo "==================== 分析 core ===================="
	-$(MAKE) --no-print-directory core
	@echo "==================== addr2line ===================="
	$(MAKE) --no-print-directory addr2line

clean:
	rm -f *.out *.o *.i *.s *.a crash.core
