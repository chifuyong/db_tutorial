# L04 的 Makefile —— 目标文件与 ELF 节区
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect clean

all: sections.out

# 只编译不链接，得到目标文件 sections.o（ELF 可重定位文件）
sections.o: sections.c
	$(CC) $(CFLAGS) -c $< -o $@

# 链接成可执行文件
sections.out: sections.o
	$(CC) $< -o $@

run: sections.out
	./sections.out

inspect: sections.o sections.out
	@echo "==================== file ===================="
	LC_ALL=C file sections.o
	@echo "==================== objdump -h（节头：大小/地址/文件偏移） ===================="
	LC_ALL=C objdump -h sections.o
	@echo "==================== readelf -S（节区类型，注意 .bss 是 NOBITS） ===================="
	LC_ALL=C readelf -S sections.o
	@echo "==================== nm -S（符号：T/D/B/R，小写=本地） ===================="
	LC_ALL=C nm -S sections.o
	@echo "==================== size（.o vs .out 的 text/data/bss） ===================="
	LC_ALL=C size sections.o sections.out
	@echo "==================== 文件实际大小 ===================="
	@ls -l sections.o sections.out

clean:
	rm -f *.out *.o *.i *.s a.out
