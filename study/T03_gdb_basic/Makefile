# T03 的 Makefile —— gdb 基础
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run gdb inspect clean

all: debug.out

debug.out: debug.c
	$(CC) $(CFLAGS) $< -o $@

run: debug.out
	./debug.out

# 用批处理演示：断点 -> next -> step -> finish -> print -> continue
gdb: debug.out
	gdb -q -batch \
		-ex 'set pagination off' \
		-ex 'set debuginfod enabled off' \
		-ex 'break main' \
		-ex 'run' \
		-ex 'echo \n===== 刚进入 main =====\n' -ex 'bt' \
		-ex 'next' \
		-ex 'next' \
		-ex 'echo \n===== 即将调用 add =====\n' -ex 'info locals' \
		-ex 'step' \
		-ex 'echo \n===== 进入 add =====\n' -ex 'bt' -ex 'info args' \
		-ex 'next' \
		-ex 'print s' \
		-ex 'finish' \
		-ex 'next' \
		-ex 'print z' \
		-ex 'continue' \
		./debug.out

inspect: debug.out
	@echo "==================== 运行 ===================="
	./debug.out
	@echo "==================== gdb 会话 ===================="
	$(MAKE) --no-print-directory gdb

clean:
	rm -f *.out *.o *.i *.s *.a
