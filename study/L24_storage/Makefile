# L24 的 Makefile —— 存储类别与作用域
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run inspect clean

all: storage.out

storage.out: storage.c
	$(CC) $(CFLAGS) $< -o $@

run: storage.out
	./storage.out

inspect: storage.out
	@echo "==================== 运行 ===================="
	./storage.out
	@echo "==================== 符号（看 g/sg/eg 的链接属性）===================="
	LC_ALL=C nm storage.out | LC_ALL=C grep -E ' (g|sg|eg|file_helper|main)'

clean:
	rm -f *.out *.o *.i *.s *.a a.out
