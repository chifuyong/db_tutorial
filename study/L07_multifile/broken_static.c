/*
 * broken_static.c —— 反例：试图引用 counter.c 里用 static 藏起来的变量
 *
 * counter.c 里 internal_calls 是 static，符号是“本地(b)”。
 * 本文件在另一个 .o 里，无法引用它 -> 链接时报 undefined reference。
 */

#include <stdio.h>

extern int internal_calls;   /* 徒劳：它在 counter.o 里是本地符号 */

int main(void)
{
    printf("%d\n", internal_calls);
    return 0;
}
