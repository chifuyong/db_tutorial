/*
 * T06 bugs.c —— Sanitizer 演示：栈越界 / UAF / 泄漏 / 有符号溢出 / 非法移位
 *
 * 用法： ./bugs_asan.out <oob|uaf|leak|overflow|shift>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static void stack_oob(void)
{
    int a[4] = { 1, 2, 3, 4 };
    int n = 4;
    for (int i = 0; i <= n; i++) {   /* 越界写 a[4] */
        a[i] = i;
    }
    printf("%d\n", a[n]);
}

static void heap_uaf(void)
{
    int *p = malloc(sizeof(int));
    if (p == NULL) {
        return;
    }
    *p = 1;
    free(p);
    printf("%d\n", *p);              /* use-after-free */
}

static void memory_leak(void)
{
    void *q = malloc(64);
    (void)q;                         /* 不 free */
}

static void signed_overflow(void)
{
    int x = INT_MAX;
    x = x + 1;                       /* 有符号溢出：UB */
    printf("%d\n", x);
}

static void bad_shift(void)
{
    int x = 1;
    int n = 40;                      /* 对 32 位 int，移位 40 位是 UB */
    printf("%d\n", x << n);
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        printf("usage: %s <oob|uaf|leak|overflow|shift>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "oob") == 0) {
        stack_oob();
    } else if (strcmp(argv[1], "uaf") == 0) {
        heap_uaf();
    } else if (strcmp(argv[1], "leak") == 0) {
        memory_leak();
    } else if (strcmp(argv[1], "overflow") == 0) {
        signed_overflow();
    } else if (strcmp(argv[1], "shift") == 0) {
        bad_shift();
    } else {
        printf("unknown mode: %s\n", argv[1]);
        return 1;
    }
    return 0;
}
