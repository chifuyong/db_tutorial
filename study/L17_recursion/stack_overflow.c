/*
 * ============================================================================
 * L17 stack_overflow.c —— 无限递归：把栈撑爆
 * ============================================================================
 *
 * 每层递归都有一个 1KB 的局部数组 pad，递归不会返回。
 * 栈是有限的（Linux 默认通常 8MB，可用 ulimit -s 查看），
 * 于是很快就会“栈溢出” -> 段错误 / StackOverflow。
 *
 * 用 volatile 修饰 pad，防止编译器把“没用的数组”优化掉。
 *
 * 这个程序【故意】会崩溃，用于观察现象，不是正常示例。
 */

#include <stdio.h>

static unsigned long depth = 0;   /* 当前递归深度（全局，便于观察） */

static void recurse(void)
{
    volatile char pad[1024];      /* 每层占 1KB 栈 */
    pad[0] = (char)depth;         /* 用一下，防止被优化掉 */
    depth++;

    recurse();                    /* 没有终止条件：无限递归 */

    (void)pad[0];                 /* 正常情况下走不到这里 */
}

int main(void)
{
    recurse();
    printf("depth = %lu\n", depth); /* 永远到不了 */
    return 0;
}
