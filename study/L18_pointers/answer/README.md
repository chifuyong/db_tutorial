# L18 练习参考答案

## 练习 1：指针版 swap

```c
#include <stdio.h>

void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

int main(void)
{
    int x = 1, y = 2;
    swap(&x, &y);
    printf("x=%d y=%d\n", x, y);   /* x=2 y=1 */
    return 0;
}
```

`swap` 拿到的是 `x`、`y` 的地址，通过 `*a`、`*b` 读写的就是 `main` 里的变量。

## 练习 2：不同指针 +1 的步长

```c
char   *pc = (char *)0x1000;
int    *pi = (int *)0x1000;
double *pd = (double *)0x1000;

printf("char*   +1: %td\n", (char *)(pc + 1) - (char *)pc);   /* 1 */
printf("int*    +1: %td\n", (char *)(pi + 1) - (char *)pi);   /* 4 */
printf("double* +1: %td\n", (char *)(pd + 1) - (char *)pd);   /* 8 */
```

指针算术单位是 `sizeof(*p)`：`char` 1 字节、`int` 4 字节、`double` 8 字节。

> 注意：把整数直接转成指针并解引用是 UB；这里只做地址算术演示，不解引用。

## 练习 3：为什么解引用 NULL 会崩

`NULL` 在 x86-64 Linux 上就是地址 `0`。`*p` 会尝试读地址 0 处的 `int`，
而进程地址空间的第 0 页通常**没有映射**，于是 CPU 触发缺页异常，内核向进程发送 SIGSEGV，
进程以段错误终止。C 标准里这属于**未定义行为**，崩溃只是常见表现之一。
