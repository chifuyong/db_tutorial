# T01 的 Makefile —— gcc 常用选项
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run deps warnings werror pic inspect clean

all: debug.out

# -O0 -g：适合调试
debug.out: gcc_demo.c
	$(CC) $(CFLAGS) $< -o $@

# -O2 -DNDEBUG：发布版
release.out: gcc_demo.c
	$(CC) -std=c11 -O2 -DNDEBUG $< -o $@

# -D 定义宏：编译期改变 VALUE
value.out: gcc_demo.c
	$(CC) $(CFLAGS) -DVALUE=99 $< -o $@

run: debug.out value.out release.out
	@echo "== -O0 =="; ./debug.out
	@echo "== -DVALUE=99 =="; ./value.out
	@echo "== -O2 =="; ./release.out

# 依赖生成：-M 包含系统头，-MM 不包含
deps: gcc_demo.c
	@echo "== gcc -MM =="
	@$(CC) -MM gcc_demo.c
	@echo "== gcc -M（会包含系统头，非常长，这里只看前 3 行）=="
	@$(CC) -M gcc_demo.c | head -3

# -Wall 报未使用变量
warnings: warn.c
	@echo "== gcc -Wall -c warn.c =="
	-@$(CC) -Wall -c warn.c -o /dev/null

# -Werror 把警告变成错误（预期失败）
werror: warn.c
	@echo "== gcc -Wall -Werror -c warn.c（预期失败）=="
	-@$(CC) -Wall -Wextra -Wpedantic -Werror -c warn.c -o /dev/null

# -fPIC -shared 生成共享库
libdemo.so: gcc_demo.c
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@

pic: libdemo.so
	@echo "生成 libdemo.so"; LC_ALL=C file libdemo.so

inspect: run deps warnings werror
	@echo "== file =="; LC_ALL=C file debug.out
	@echo "== size =="; LC_ALL=C size debug.out

clean:
	rm -f *.out *.o *.so *.i *.s *.a
