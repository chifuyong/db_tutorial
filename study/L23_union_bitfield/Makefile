# L23 的 Makefile —— union / enum / 位域
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect clean

all: union_bitfield.out

union_bitfield.out: union_bitfield.c
	$(CC) $(CFLAGS) $< -o $@

run: union_bitfield.out
	./union_bitfield.out

inspect: union_bitfield.out
	@echo "==================== 运行 ===================="
	./union_bitfield.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
