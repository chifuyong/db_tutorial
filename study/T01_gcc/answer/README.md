# T01 练习参考答案

## 练习 1：`-DVALUE=7`

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g -O0 -DVALUE=7 gcc_demo.c -o v7.out
./v7.out
```

输出：

```text
VALUE=7 square(3)=9
```

`-D` 等价于在源码开头写 `#define VALUE 7`（预处理阶段生效）。

## 练习 2：`-M` 与 `-MM`

```bash
gcc -MM gcc_demo.c | wc -l
gcc -M  gcc_demo.c | wc -l
```

本机结果：`-MM` 只有 1 行；`-M` 有很多行（因为包含 `/usr/include` 下的系统头，
以及它们层层 include 的文件）。写 Makefile 自动依赖时通常用 `-MM`，避免依赖系统头变化。

## 练习 3：消除未使用变量警告

```c
#include <stdio.h>

int main(void)
{
    int unused = 0;
    (void)unused;    /* 显式表示：我知道它没用，别警告 */
    printf("hi\n");
    return 0;
}
```

或者直接删掉 `unused`。然后用：

```bash
gcc -Wall -Wextra -Wpedantic -Werror -c warn.c -o /dev/null
```

编译通过，无警告。
