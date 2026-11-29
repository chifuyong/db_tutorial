/*
 * ============================================================================
 * L25 bugs.c —— 用 AddressSanitizer 抓典型的堆错误
 * ============================================================================
 *
 * 用法：  ./heap_bugs_asan.out <uaf|overflow|double_free|leak>
 *
 *   uaf         : use-after-free，释放后继续用
 *   overflow    : 堆缓冲区越界写
 *   double_free : 重复 free
 *   leak        : 申请后不释放（LeakSanitizer 在退出时报告）
 *
 * 这个程序故意制造错误；必须用 -fsanitize=address 编译，否则可能不报错/直接崩。
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void use_after_free(void)
{
    int *p = malloc(4 * sizeof(int));
    if (p == NULL) {
        return;
    }
    p[0] = 1;
    free(p);
    /* 错：p 已经失效，再访问是 use-after-free */
    p[0] = 2;
    printf("%d\n", p[0]);
}

static void heap_overflow(void)
{
    char *p = malloc(8);
    if (p == NULL) {
        return;
    }
    /* 错：只申请了 8 字节，却写了 16 字节 */
    for (int i = 0; i < 16; i++) {
        p[i] = 'A';
    }
    printf("%.16s\n", p);
    free(p);
}

static void double_free(void)
{
    int *p = malloc(sizeof(int));
    if (p == NULL) {
        return;
    }
    free(p);
    /* 错：同一个指针 free 两次 */
    free(p);
}

static void leak(void)
{
    for (int i = 0; i < 3; i++) {
        void *q = malloc(100);
        (void)q;   /* 申请了却从不 free */
    }
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        printf("usage: %s <uaf|overflow|double_free|leak>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "uaf") == 0) {
        use_after_free();
    } else if (strcmp(argv[1], "overflow") == 0) {
        heap_overflow();
    } else if (strcmp(argv[1], "double_free") == 0) {
        double_free();
    } else if (strcmp(argv[1], "leak") == 0) {
        leak();
    } else {
        printf("unknown mode: %s\n", argv[1]);
        return 1;
    }

    return 0;
}
