# L07 的 Makefile —— 多文件工程、static/extern、符号可见性
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run broken inspect clean

all: app.out

main.o: main.c app.h
	$(CC) $(CFLAGS) -c main.c -o main.o

counter.o: counter.c app.h
	$(CC) $(CFLAGS) -c counter.c -o counter.o

helper.o: helper.c app.h
	$(CC) $(CFLAGS) -c helper.c -o helper.o

# 三个目标文件一起链接
app.out: main.o counter.o helper.o
	$(CC) $^ -o $@

run: app.out
	./app.out

# 反例：从另一个文件引用 counter.c 的 static 变量，链接失败（- 前缀让 make 继续）
broken_static.o: broken_static.c
	$(CC) $(CFLAGS) -c broken_static.c -o broken_static.o

broken: broken_static.o counter.o
	-$(CC) broken_static.o counter.o -o broken.out

inspect: main.o counter.o helper.o app.out
	@echo "==================== counter.o：T 对外，b/t 私有 ===================="
	LC_ALL=C nm counter.o
	@echo "==================== helper.o：D 全局变量，U 跨文件引用 ===================="
	LC_ALL=C nm helper.o
	@echo "==================== main.o：几乎都是 U ===================="
	LC_ALL=C nm main.o
	@echo "==================== app.out：全部接好 ===================="
	LC_ALL=C nm app.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
