# T02 练习参考答案

## 练习 1：新增 `sub.c`

`sub.h`：

```c
#ifndef SUB_H
#define SUB_H
int sub(int a, int b);
#endif
```

`sub.c`：

```c
#include "sub.h"
int sub(int a, int b) { return a - b; }
```

`Makefile` 只改一行：

```make
SRC := calc.c util.c sub.c
```

因为 `OBJ`、`DEPS` 都是从 `SRC` 推导的，`%.o: %.c` 模式规则会自动处理 `sub.c -> sub.o`，
链接规则 `$^` 也会自动包含 `sub.o`。

## 练习 2：改头文件触发重编

```bash
touch util.h
make -n
```

本机输出（节选）：

```text
gcc ... -c calc.c -o calc.o
gcc ... -c util.c -o util.o
gcc calc.o util.o -o calc
```

因为 `calc.d`/`util.d` 里记录了：

```text
util.o: util.c util.h
```

make 读到 `util.h` 比 `.o` 新，就重编依赖它的目标。

## 练习 3：自动变量

链接规则：

```make
$(TARGET): $(OBJ)
	$(CC) $^ -o $@
```

- `$@` = 目标 = `calc`
- `$<` = 第一个依赖 = `calc.o`
- `$^` = 所有依赖 = `calc.o util.o`

所以展开为 `gcc calc.o util.o -o calc`。
