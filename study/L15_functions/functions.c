/*
 * ============================================================================
 * L15 functions.c —— 函数调用：参数怎么传、返回值怎么回
 * ============================================================================
 *
 * x86-64 System V 调用约定（本课重点）：
 *   整型/指针参数依次用：rdi, rsi, rdx, rcx, r8, r9（共 6 个）
 *   超过 6 个的参数放在【栈】上（调用者的栈帧里，被调用者通过 rbp+ 访问）
 *   返回值放在 rax
 *
 * 本文件用几个例子覆盖：
 *   - 2 个参数、6 个参数、8 个参数（看第 7/8 个怎么上栈）
 *   - 指针参数（在 rdi 里传地址，函数里通过地址读写）
 */

#include <stdio.h>

int add(int a, int b)
{
    return a + b;
}

int add6(int a, int b, int c, int d, int e, int f)
{
    return a + b + c + d + e + f;
}

int add8(int a, int b, int c, int d, int e, int f, int g, int h)
{
    /* g、h 是第 7、8 个参数，会从栈上取（rbp+16 / rbp+24） */
    return a + b + c + d + e + f + g + h;
}

/* 指针参数：p 在 rdi，函数通过 [rdi] 读写调用者的变量 */
void inc_ptr(int *p)
{
    (*p)++;
}

int main(void)
{
    printf("add(2,3)          = %d\n", add(2, 3));
    printf("add6(1..6)        = %d\n", add6(1, 2, 3, 4, 5, 6));
    printf("add8(1..8)        = %d\n", add8(1, 2, 3, 4, 5, 6, 7, 8));

    int v = 10;
    inc_ptr(&v);
    printf("inc_ptr: v        = %d\n", v);

    return 0;
}
