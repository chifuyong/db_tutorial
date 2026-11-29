/*
 * ============================================================================
 * L14 control.c —— 控制流：if / 循环 / switch 在汇编里长什么样
 * ============================================================================
 *
 * 控制流最终都会变成「比较 + 条件跳转」或「跳转表」：
 *   - if/else      -> cmp + 条件跳转（或 cmov）
 *   - for/while    -> 初始化 + 条件判断 + 循环体 + 跳回
 *   - switch       -> 稀疏时逐项比较；密集时可能生成“跳转表”(jump table)
 *
 * 编译时用 -O0 和 -O2 各生成一份汇编，对比看优化差异。
 */

#include <stdio.h>

int classify(int x)
{
    if (x < 0) {
        return -1;
    } else if (x == 0) {
        return 0;
    } else {
        return 1;
    }
}

int sum_to(int n)
{
    int s = 0;
    for (int i = 1; i <= n; i++) {
        s += i;
    }
    return s;
}

int while_count(unsigned n)
{
    int count = 0;
    while (n > 0) {
        n >>= 1;      /* 每次右移一位，数 n 有多少个二进制位 */
        count++;
    }
    return count;
}

/* 密集 case（0..5 连续）：优化后常生成跳转表。
 * 返回值故意不规则，避免被优化成一条公式。 */
int switch_dense(int x)
{
    switch (x) {
        case 0: return 10;
        case 1: return 99;
        case 2: return 5;
        case 3: return 77;
        case 4: return 33;
        case 5: return 1;
        default: return -1;
    }
}

/* 稀疏 case（间隔很大）：通常退回逐项比较 */
int switch_sparse(int x)
{
    switch (x) {
        case 1:    return 100;
        case 10:   return 200;
        case 100:  return 300;
        case 1000: return 400;
        default:   return -1;
    }
}

int main(void)
{
    printf("classify(-5,0,7) = %d %d %d\n",
           classify(-5), classify(0), classify(7));
    printf("sum_to(10)        = %d\n", sum_to(10));
    printf("while_count(255)  = %d\n", while_count(255));

    for (int i = -1; i <= 6; i++) {
        printf("switch_dense(%d)  = %d\n", i, switch_dense(i));
    }

    int keys[] = {1, 10, 100, 1000, 7};
    for (unsigned i = 0; i < sizeof keys / sizeof keys[0]; i++) {
        printf("switch_sparse(%d) = %d\n", keys[i], switch_sparse(keys[i]));
    }

    return 0;
}
