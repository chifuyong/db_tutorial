# L15 的 Makefile —— 函数调用与参数传递
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0
CLEAN_ASM := -fno-stack-protector -fno-asynchronous-unwind-tables

.PHONY: all run asm inspect clean

all: functions.out

functions.out: functions.c
	$(CC) $(CFLAGS) $< -o $@

functions.s: functions.c
	$(CC) $(CFLAGS) $(CLEAN_ASM) -S -masm=intel $< -o $@

asm: functions.s

run: functions.out
	./functions.out

inspect: functions.out functions.s
	@echo "==================== 运行结果 ===================="
	./functions.out
	@echo "==================== add：rdi/rsi 传参，rax 返回 ===================="
	@sed -n '/^add:/,/\.size/p' functions.s
	@echo "==================== add8：第 7/8 个参数在栈上 ===================="
	@sed -n '/^add8:/,/\.size/p' functions.s
	@echo "==================== inc_ptr：rdi 传地址，读写内存 ===================="
	@sed -n '/^inc_ptr:/,/\.size/p' functions.s

clean:
	rm -f *.out *.o *.i *.s *.a a.out
