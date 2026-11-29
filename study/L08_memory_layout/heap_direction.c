/*
 * heap_direction.c —— 证明“堆向高地址生长” + 看清 malloc 的对齐/开销
 *
 * 连续 malloc 几块内存，打印地址：
 *   - 地址大体递增 -> 堆向高地址扩展；
 *   - 相邻块之间不是正好 16 字节，而是 32 字节左右，
 *     因为 glibc 的 malloc 每个 chunk 有头部/对齐开销（下一批 L25 会深入）。
 */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    /* 每块申请 16 字节 */
    int *a = malloc(16);
    int *b = malloc(16);
    int *c = malloc(16);

    if (a == NULL || b == NULL || c == NULL) {
        return 1;
    }

    printf("a = %p\n", (void *)a);
    printf("b = %p\n", (void *)b);
    printf("c = %p\n", (void *)c);

    printf("b - a = %ld 字节\n", (long)((char *)b - (char *)a));
    printf("c - b = %ld 字节\n", (long)((char *)c - (char *)b));

    free(a);
    free(b);
    free(c);
    return 0;
}
