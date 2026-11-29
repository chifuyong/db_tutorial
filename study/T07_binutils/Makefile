# T07 的 Makefile —— binutils / ELF 实战
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect clean

all: elfdemo.out libelfdemo.a

# 目标文件
elfdemo.o: elfdemo.c
	$(CC) $(CFLAGS) -c $< -o $@

# 可执行文件
elfdemo.out: elfdemo.o
	$(CC) $< -o $@

# 静态库（归档）
libelfdemo.a: elfdemo.o
	ar rcs $@ $^

run: elfdemo.out
	./elfdemo.out

inspect: elfdemo.o elfdemo.out libelfdemo.a
	@echo "==================== file ===================="
	LC_ALL=C file elfdemo.o elfdemo.out libelfdemo.a
	@echo "==================== size ===================="
	LC_ALL=C size elfdemo.o elfdemo.out
	@echo "==================== readelf -h（ELF 头）===================="
	LC_ALL=C readelf -h elfdemo.out
	@echo "==================== readelf -S（节区，节选）===================="
	LC_ALL=C readelf -S elfdemo.out | LC_ALL=C grep -E '\.(text|rodata|data|bss|symtab|strtab) '
	@echo "==================== nm（符号）===================="
	LC_ALL=C nm elfdemo.out | LC_ALL=C grep -E ' (T|t|D|d|B|b|R|r) '
	@echo "==================== objdump -d main（反汇编）===================="
	LC_ALL=C objdump -d --no-show-raw-insn elfdemo.out | sed -n '/<main>:/,/^$$/p'
	@echo "==================== strings（找字面量）===================="
	LC_ALL=C strings elfdemo.out | LC_ALL=C grep -i 'binutils'
	@echo "==================== ar t（静态库成员）===================="
	LC_ALL=C ar t libelfdemo.a
	@echo "==================== addr2line（main 地址 -> 源码行）===================="
	@addr=$$(LC_ALL=C nm elfdemo.out | LC_ALL=C awk '/ T main/{print "0x"$$1}'); \
	echo "main = $$addr"; addr2line -e elfdemo.out -f -C "$$addr"

clean:
	rm -f *.out *.o *.i *.s *.a
