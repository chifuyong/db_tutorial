# L16 的 Makefile —— 栈帧与 gdb
CC      := gcc
# 关闭栈保护，避免 canary 干扰初学者观察栈帧；-g 提供调试信息给 gdb
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0 -fno-stack-protector

.PHONY: all run asm gdb inspect clean

all: stack_frame.out

stack_frame.out: stack_frame.c
	$(CC) $(CFLAGS) $< -o $@

stack_frame.s: stack_frame.c
	$(CC) $(CFLAGS) -fno-asynchronous-unwind-tables -S -masm=intel $< -o $@

asm: stack_frame.s

run: stack_frame.out
	./stack_frame.out

# 用 gdb 批处理，在 callee 的关键行停下来观察栈帧
gdb: stack_frame.out
	gdb -q -batch \
		-ex 'set pagination off' \
		-ex 'set confirm off' \
		-ex 'break stack_frame.c:31' \
		-ex 'run' \
		-ex 'echo \n===== bt（调用栈）=====\n' \
		-ex 'bt' \
		-ex 'echo \n===== info frame（当前帧）=====\n' \
		-ex 'info frame' \
		-ex 'echo \n===== 寄存器 =====\n' \
		-ex 'info registers rbp rsp rip' \
		-ex 'echo \n===== 参数与局部变量 =====\n' \
		-ex 'print a' \
		-ex 'print b' \
		-ex 'print sum' \
		-ex 'print diff' \
		-ex 'echo \n===== 栈顶内存（从 rsp 往上）=====\n' \
		-ex 'x/16gx $$rsp' \
		-ex 'echo \n===== 帧内内存（从 rbp-16 开始，含局部变量）=====\n' \
		-ex 'x/12gx $$rbp-16' \
		-ex 'echo \n===== 当前指令 =====\n' \
		-ex 'x/6i $$rip' \
		./stack_frame.out

inspect: stack_frame.out stack_frame.s
	@echo "==================== 运行 ===================="
	./stack_frame.out
	@echo "==================== callee 汇编（序幕/尾声） ===================="
	@sed -n '/^callee:/,/\.size/p' stack_frame.s
	@echo "==================== gdb 观察栈帧 ===================="
	$(MAKE) --no-print-directory gdb

clean:
	rm -f *.out *.o *.i *.s *.a a.out
