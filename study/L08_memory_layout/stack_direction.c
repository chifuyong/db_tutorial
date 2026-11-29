/*
 * stack_direction.c —— 证明“栈向低地址生长”
 *
 * 我们一层层调用函数，每层都有一个局部变量（都在栈上）。
 * 打印它们的地址，会发现：调用越深，局部变量地址越【小】。
 * 说明每次函数调用，栈顶 rsp 都在向低地址移动。
 */
#include <stdio.h>

static void level3(void)
{
    int c = 3;
    printf("level3 &c = %p\n", (void *)&c);
}

static void level2(void)
{
    int b = 2;
    printf("level2 &b = %p\n", (void *)&b);
    level3();
}

static void level1(void)
{
    int a = 1;
    printf("level1 &a = %p\n", (void *)&a);
    level2();
}

int main(void)
{
    int m = 0;
    printf("main   &m = %p\n", (void *)&m);
    level1();
    return 0;
}
