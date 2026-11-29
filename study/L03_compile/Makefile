# L03 的 Makefile —— C 编译到汇编
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0
# 让汇编更干净：去掉栈保护与异常展开信息（不影响语义，便于阅读）
CLEAN_ASM := -fno-stack-protector -fno-asynchronous-unwind-tables

.PHONY: all run asm asm_intel asm_O2 inspect clean

all: compile.out

compile.out: compile.c
	$(CC) $(CFLAGS) $< -o $@

# 默认 AT&T 语法的汇编
compile.s: compile.c
	$(CC) $(CFLAGS) $(CLEAN_ASM) -S $< -o $@

# Intel 语法（更接近我们平时读的写法）
compile_intel.s: compile.c
	$(CC) $(CFLAGS) $(CLEAN_ASM) -S -masm=intel $< -o $@

# -O2 优化后的汇编，和 -O0 对比
compile_O2.s: compile.c
	$(CC) -std=c11 -O2 $(CLEAN_ASM) -S -masm=intel $< -o $@

asm: compile.s
asm_intel: compile_intel.s
asm_O2: compile_O2.s

run: compile.out
	./compile.out

inspect: compile.out compile_intel.s compile_O2.s
	@echo "==================== 运行结果 ===================="
	./compile.out
	@echo "==================== -O0 汇编 (Intel 语法) ===================="
	@sed -n '/^add:/,/ret/p' compile_intel.s
	@echo "---- main ----"
	@sed -n '/^main:/,/ret/p' compile_intel.s
	@echo "==================== -O2 汇编 (Intel 语法) ===================="
	@sed -n '/^add:/,/ret/p' compile_O2.s
	@echo "---- main ----"
	@sed -n '/^main:/,/ret/p' compile_O2.s

clean:
	rm -f *.out *.o *.i *.s a.out
