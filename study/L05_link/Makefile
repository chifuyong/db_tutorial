# L05 的 Makefile —— 链接：符号解析、重定位、静态库
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run broken inspect clean

all: app.out app_lib.out

main.o: main.c math_utils.h
	$(CC) $(CFLAGS) -c main.c -o main.o

math_utils.o: math_utils.c math_utils.h
	$(CC) $(CFLAGS) -c math_utils.c -o math_utils.o

# 方式一：直接链接两个目标文件
app.out: main.o math_utils.o
	$(CC) main.o math_utils.o -o app.out

# 把 math_utils.o 打包成静态库 libmathutils.a
libmathutils.a: math_utils.o
	ar rcs $@ $^

# 方式二：链接静态库（-L. 指定库路径，-lmathutils 找 libmathutils.a）
# 注意顺序：引用方 main.o 必须放在被引用的库前面
app_lib.out: main.o libmathutils.a
	$(CC) main.o -L. -lmathutils -o app_lib.out

run: all
	@echo "===== 直接链接两个 .o 的可执行文件 ====="
	./app.out
	@echo "===== 链接静态库的可执行文件 ====="
	./app_lib.out

# 故意省略 math_utils.o，演示“未定义引用”的链接错误（前面加 - 让 make 不中断）
broken: main.o
	-$(CC) main.o -o broken.out

inspect: main.o math_utils.o libmathutils.a app.out
	@echo "==================== main.o 符号（注意 U） ===================="
	LC_ALL=C nm main.o
	@echo "==================== math_utils.o 符号（T/D 已定义） ===================="
	LC_ALL=C nm math_utils.o
	@echo "==================== main.o 重定位项（只看 .text） ===================="
	LC_ALL=C objdump -r -j .text main.o
	@echo "==================== 静态库成员（ar t） ===================="
	LC_ALL=C ar t libmathutils.a
	@echo "==================== 最终可执行文件符号 ===================="
	LC_ALL=C nm app.out
	@echo "==================== ldd（libc 是否动态链接） ===================="
	LC_ALL=C ldd app.out

clean:
	rm -f *.out *.o *.i *.s *.a a.out
