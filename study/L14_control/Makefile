# L14 的 Makefile —— 控制流与汇编
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0
CLEAN_ASM := -fno-stack-protector -fno-asynchronous-unwind-tables

.PHONY: all run asm_O0 asm_O2 inspect clean

all: control.out

control.out: control.c
	$(CC) $(CFLAGS) $< -o $@

control_O0.s: control.c
	$(CC) $(CFLAGS) $(CLEAN_ASM) -S -masm=intel $< -o $@

control_O2.s: control.c
	$(CC) -std=c11 -O2 $(CLEAN_ASM) -S -masm=intel $< -o $@

asm_O0: control_O0.s
asm_O2: control_O2.s

run: control.out
	./control.out

inspect: control.out control_O0.s control_O2.s
	@echo "==================== 运行结果 ===================="
	./control.out
	@echo "==================== -O0: classify（比较 + 条件跳转） ===================="
	@sed -n '/^classify:/,/\.size/p' control_O0.s
	@echo "==================== -O0: sum_to（循环） ===================="
	@sed -n '/^sum_to:/,/\.size/p' control_O0.s
	@echo "==================== -O0: switch_sparse（逐项比较） ===================="
	@sed -n '/^switch_sparse:/,/\.size/p' control_O0.s
	@echo "==================== -O2: switch_dense（跳转表 CSWTCH.5） ===================="
	@sed -n '/^switch_dense:/,/\.size/p' control_O2.s
	@sed -n '/^CSWTCH.5:/,/^\.section/p' control_O2.s
	@echo "==================== -O2: switch_sparse（比较树 + cmove） ===================="
	@sed -n '/^switch_sparse:/,/\.size/p' control_O2.s

clean:
	rm -f *.out *.o *.i *.s *.a a.out
