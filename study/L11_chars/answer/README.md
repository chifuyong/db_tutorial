# L11 练习参考答案

## 练习 1：`sizeof` 与 `strlen` 为什么差 1

```c
printf("sizeof = %zu\n", sizeof("hello"));   /* 6 */
printf("strlen = %zu\n", strlen("hello"));   /* 5 */
```

`"hello"` 的存储是 `h e l l o \0`，共 6 字节。
`sizeof` 统计的是存储大小（6）；`strlen` 数到 `'\0'` 之前（5）。

## 练习 2：改字面量 vs 改数组

```c
/* 版本 A：指针指向 .rodata 字面量 */
char *p = "hello";
p[0] = 'H';          /* 未定义行为 */

/* 版本 B：数组，内容在可写的栈上 */
char s[] = "hello";
s[0] = 'H';          /* 合法 */
```

本机实测版本 A：

```text
段错误 (核心已转储)
退出码 139
```

因为字面量在只读的 `.rodata`，写它会被操作系统以段错误终止。
版本 B 正常，输出 `Hello`。

## 练习 3：`"你好"` 的字节

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    const char *z = "你好";
    size_t n = strlen(z);
    printf("len=%zu bytes:", n);
    for (size_t i = 0; i < n + 1; i++) {           /* +1 连 '\0' 一起看 */
        printf(" %02x", (unsigned char)z[i]);
    }
    printf("\n");
    return 0;
}
```

本机实测：

```text
len=6 bytes: e4 bd a0 e5 a5 bd 00
```

- `你` = `U+4F60` → `e4 bd a0`
- `好` = `U+597D` → `e5 a5 bd`
- `00` 是结尾 `'\0'`

所以字符串长度是 6 字节，存储（含 NUL）是 7 字节。`strlen` 返回 6，`sizeof` 如果是数组则为 7。
