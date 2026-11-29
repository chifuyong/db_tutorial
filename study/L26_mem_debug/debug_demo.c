/*
 * ============================================================================
 * L26 debug_demo.c —— 用 gdb + Sanitizer 调试内存问题
 * ============================================================================
 *
 * 用法： ./debug_demo.out <oob|null|uaf|leak>
 *
 *   oob  : 数组越界（for 条件写成 i <= n）
 *   null : 解引用空指针
 *   uaf  : use-after-free
 *   leak : 内存泄漏
 *
 * 同一份源码准备两个构建：
 *   debug_demo.out       —— 不加 Sanitizer，配合 gdb 单步观察
 *   debug_demo_asan.out  —— 加 ASan/UBSan，运行时精准报错
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* BUG：i <= n 会多访问一个元素（a[n] 越界） */
static int sum_array(const int *a, int n)
{
    int s = 0;
    for (int i = 0; i <= n; i++) {
        s += a[i];
    }
    return s;
}

static void null_deref(void)
{
    int *p = NULL;
    *p = 1;            /* BUG：解引用空指针 */
}

static void use_after_free(void)
{
    int *p = malloc(4 * sizeof(int));
    if (p == NULL) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        p[i] = i;
    }
    free(p);
    printf("%d\n", p[0]);   /* BUG：释放后继续读 */
}

static void leak(void)
{
    int *p = malloc(100);
    (void)p;                /* BUG：申请后从不 free */
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        printf("usage: %s <oob|null|uaf|leak>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "oob") == 0) {
        int a[4] = { 1, 2, 3, 4 };
        printf("sum = %d\n", sum_array(a, 4));
    } else if (strcmp(argv[1], "null") == 0) {
        null_deref();
    } else if (strcmp(argv[1], "uaf") == 0) {
        use_after_free();
    } else if (strcmp(argv[1], "leak") == 0) {
        leak();
    } else {
        printf("unknown mode: %s\n", argv[1]);
        return 1;
    }

    return 0;
}
