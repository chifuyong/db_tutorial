# T04 的 Makefile —— gdb 进阶
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run gdb inspect clean

all: advanced.out

advanced.out: advanced.c
	$(CC) $(CFLAGS) $< -o $@

run: advanced.out
	./advanced.out

# 用脚本演示 watchpoint / 条件断点 / commands / display / x / set var
gdb: advanced.out
	gdb -q -batch -x gdb_cmds.txt ./advanced.out

inspect: advanced.out
	@echo "==================== 运行 ===================="
	./advanced.out
	@echo "==================== gdb 脚本会话 ===================="
	$(MAKE) --no-print-directory gdb

clean:
	rm -f *.out *.o *.i *.s *.a
