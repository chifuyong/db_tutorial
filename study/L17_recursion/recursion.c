/*
 * ============================================================================
 * L17 recursion.c —— 递归：每一次调用都吃一块栈
 * ============================================================================
 *
 * 递归函数并不是“零成本”的：每深入一层，就多一个栈帧
 * （返回地址、保存的 rbp、局部变量……）。
 *
 * 本文件对比三种写法：
 *   fact(n)      : 普通递归，返回路径上还要做乘法
 *   sum_rec(n)   : 普通递归求和
 *   sum_tail(n)  : 尾递归形式（递归调用是最后一步，理论上可优化成循环）
 *
 * 注意：C 标准不保证尾调用优化；GCC 在 -O2 下常常会做（见 README）。
 */

#include <stdio.h>

unsigned long long fact(int n)
{
    if (n <= 1) {
        return 1;
    }
    /* 递归调用之后还要乘以 n，所以不是尾递归 */
    return (unsigned long long)n * fact(n - 1);
}

unsigned long long sum_rec(int n)
{
    if (n == 0) {
        return 0;
    }
    /* 递归调用之后还要加 n，也不是尾递归 */
    return (unsigned long long)n + sum_rec(n - 1);
}

unsigned long long sum_tail(int n, unsigned long long acc)
{
    if (n == 0) {
        return acc;
    }
    /* 递归调用就是最后一步：尾递归 */
    return sum_tail(n - 1, acc + (unsigned long long)n);
}

int main(void)
{
    for (int i = 0; i <= 10; i++) {
        printf("fact(%2d) = %llu\n", i, fact(i));
    }
    printf("sum_rec(100)      = %llu\n", sum_rec(100));
    printf("sum_tail(100, 0)  = %llu\n", sum_tail(100, 0));
    return 0;
}
