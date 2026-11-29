/*
 * ============================================================================
 * L09 overflow.c —— 有符号溢出是“未定义行为”，用 UBSan 抓现行
 * ============================================================================
 *
 * 无符号整数溢出：定义良好，按 2^N 取模回绕。
 *
 * 有符号整数溢出：C 标准规定为【未定义行为(UB)】。
 *   编译器可以假设它“永远不会发生”，从而做任意优化。
 *
 * 本文件用 -fsanitize=undefined -fno-sanitize-recover=all 编译，
 * 一旦发生有符号溢出，运行时就会打印错误并中止。
 */

#include <limits.h>
#include <stdio.h>

int main(void)
{
    int x = INT_MAX;

    printf("before: x = %d\n", x);
    fflush(stdout);      /* 确保这行在崩溃前输出 */

    x = x + 1;           /* INT_MAX + 1：有符号溢出 -> UB，UBSan 在此报错 */

    printf("after:  x = %d\n", x);
    return 0;
}
