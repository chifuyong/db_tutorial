# L22 的 Makefile —— 结构体布局与对齐
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect clean

all: struct_layout.out

struct_layout.out: struct_layout.c
	$(CC) $(CFLAGS) $< -o $@

run: struct_layout.out
	./struct_layout.out

inspect: struct_layout.out
	@echo "==================== 运行 ===================="
	./struct_layout.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
