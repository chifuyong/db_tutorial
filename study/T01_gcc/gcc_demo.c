/*
 * T01 gcc_demo.c —— 演示 gcc 常用选项
 * 用 -DVALUE=... 可在编译期改变 VALUE。
 */
#include <stdio.h>

#ifndef VALUE
#define VALUE 10
#endif

static int square(int x)
{
    return x * x;
}

int main(void)
{
    int a = 3;
    printf("VALUE=%d square(%d)=%d\n", VALUE, a, square(a));
    return 0;
}
