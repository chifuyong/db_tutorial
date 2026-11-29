# L06 的 Makefile —— 动态链接、.so、PLT/GOT
CC       := gcc
CFLAGS   := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run missing inspect clean

all: use_greet.out

# 生成共享库：-fPIC（位置无关）+ -shared
libgreet.so: libgreet.c greet.h
	$(CC) $(CFLAGS) -fPIC -shared libgreet.c -o libgreet.so

use_greet.o: use_greet.c greet.h
	$(CC) $(CFLAGS) -c use_greet.c -o use_greet.o

# 链接共享库，并用 rpath 告诉加载器“去可执行文件所在目录找 libgreet.so”
# Makefile 里写 $$ORIGIN（$ 要转义成 $$），最终传给链接器的是字面量 $ORIGIN
use_greet.out: use_greet.o libgreet.so
	$(CC) use_greet.o -L. -lgreet -Wl,-rpath,'$$ORIGIN' -o use_greet.out

run: use_greet.out
	./use_greet.out

# 反例：不加 rpath，运行时会找不到 libgreet.so（前面加 - 让 make 继续）
use_greet_norpath.out: use_greet.o libgreet.so
	$(CC) use_greet.o -L. -lgreet -o $@

missing: use_greet_norpath.out
	-./use_greet_norpath.out

inspect: use_greet.out libgreet.so
	@echo "==================== file ===================="
	LC_ALL=C file libgreet.so use_greet.out
	@echo "==================== ldd use_greet.out ===================="
	LC_ALL=C ldd use_greet.out
	@echo "==================== readelf -d use_greet.out（NEEDED / RUNPATH） ===================="
	LC_ALL=C readelf -d use_greet.out
	@echo "==================== nm -D libgreet.so（动态符号表） ===================="
	LC_ALL=C nm -D libgreet.so
	@echo "==================== readelf -r use_greet.out（GOT/PLT 重定位） ===================="
	LC_ALL=C readelf -r use_greet.out
	@echo "==================== objdump -d：main 与 greet@plt ===================="
	LC_ALL=C objdump -d use_greet.out

clean:
	rm -f *.out *.o *.i *.s *.so *.a a.out
