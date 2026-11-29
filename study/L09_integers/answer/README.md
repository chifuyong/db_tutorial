# L09 练习参考答案

## 练习 1：判断本机字节序

```c
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint32_t v = 0x11223344u;
    unsigned char *b = (unsigned char *)&v;   /* 逐字节查看对象表示 */
    for (int i = 0; i < 4; i++) {
        printf("%02x ", b[i]);
    }
    printf("\n");
    return 0;
}
```

本机实测输出：

```text
44 33 22 11
```

低地址放的是低位字节 `0x44`，所以是**小端（little-endian）**。

## 练习 2：UBSan 抓有符号溢出

```c
#include <limits.h>
int x = INT_MAX;
x = x + 1;
```

用 `-fsanitize=undefined -fno-sanitize-recover=all` 编译运行，本机实测：

```text
runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'
```

把 `int` 改成 `unsigned int`：

```c
unsigned int x = UINT_MAX;
x = x + 1;        /* 无符号溢出：定义良好，回绕 */
```

运行输出：

```text
0
```

无符号运算按 `2^32` 取模，`UINT_MAX + 1` 回绕成 `0`，不会报错。

## 练习 3：为什么 `a+b` 是 300

```c
unsigned char a = 200, b = 100;
int s = a + b;
```

整型提升规则：`unsigned char` 的值域 `0..255` 能完全放进 `int`（`-2^31..2^31-1`），
所以 `a`、`b` 先各自转成 `int`，再在 `int` 里相加：`200 + 100 = 300`。

如果写：

```c
unsigned char c = a + b;   /* 300 -> 截断为 300 - 256 = 44 */
```

才会得到 `44`（对 `unsigned char` 取模 256）。
