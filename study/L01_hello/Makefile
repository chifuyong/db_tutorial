# L01 的 Makefile —— 构建 hello，并生成四阶段中间文件
#
# 统一编译选项（后续各课也沿用）：
#   -std=c11   使用 C11 标准
#   -Wall -Wextra -Wpedantic  打开常用警告
#   -g         生成调试信息（gdb 需要）
#   -O0        关闭优化，方便把 C 和汇编一一对应
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run temps inspect clean

all: hello.out

# 最普通的一条命令：源码直接变成可执行文件
hello.out: hello.c
	$(CC) $(CFLAGS) $< -o $@

# 观察四阶段：显式跑一遍 预处理 -> 编译 -> 汇编 -> 链接
# 这样中间文件名最干净（hello.i / hello.s / hello.o），便于后面几课逐一分析。
temps: hello.c
	$(CC) $(CFLAGS) -E hello.c -o hello.i   # 1) 预处理
	$(CC) $(CFLAGS) -S hello.i -o hello.s   # 2) 编译：生成汇编
	$(CC) $(CFLAGS) -c hello.s -o hello.o   # 3) 汇编：生成目标文件
	$(CC) $(CFLAGS) hello.o -o hello.temps.out  # 4) 链接
	@echo "生成中间文件：hello.i  hello.s  hello.o"

run: hello.out
	./hello.out
	@echo "退出码: $$?"

# 一键打印本课的关键观察信息
inspect: hello.out
	@echo "==================== file ===================="
	LC_ALL=C file hello.out
	@echo "==================== size ===================="
	LC_ALL=C size hello.out
	@echo "==================== readelf -h =============="
	LC_ALL=C readelf -h hello.out

clean:
	rm -f *.out *.o *.i *.s a.out
