# L11 的 Makefile —— 字符与字符串
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect clean

all: strings.out

strings.out: strings.c
	$(CC) $(CFLAGS) $< -o $@

run: strings.out
	./strings.out

inspect: strings.out
	@echo "==================== 运行 ===================="
	./strings.out
	@echo "==================== .rodata 里的字面量 ===================="
	LC_ALL=C objdump -s -j .rodata strings.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
