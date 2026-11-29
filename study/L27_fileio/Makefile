# L27 的 Makefile —— 文件 IO
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect clean

all: fileio.out

fileio.out: fileio.c
	$(CC) $(CFLAGS) $< -o $@

run: fileio.out
	./fileio.out

inspect: fileio.out
	@echo "==================== 运行 ===================="
	./fileio.out
	@echo "==================== demo.txt 十六进制 ===================="
	xxd demo.txt
	@echo "==================== demo.bin 十六进制（前 96 字节）===================="
	xxd -l 96 demo.bin

clean:
	rm -f *.out *.o *.i *.s *.a a.out demo.txt demo.bin
