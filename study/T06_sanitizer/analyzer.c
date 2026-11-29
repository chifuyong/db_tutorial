/*
 * T06 analyzer.c —— 给 GCC -fanalyzer 静态分析用的例子
 *
 * 不需要运行，编译器在“读代码”阶段就能发现 use-after-free 和空指针解引用。
 */
#include <stdlib.h>
#include <stdio.h>

static int uaf_example(void)
{
    int *p = malloc(sizeof *p);
    if (p == NULL) {
        return 1;
    }
    *p = 7;
    free(p);
    return *p;          /* use after free：-fanalyzer 能发现 */
}

static int null_example(void)
{
    int *q = NULL;
    *q = 1;             /* null dereference：-fanalyzer 能发现 */
    return 0;
}

int main(void)
{
    printf("%d\n", uaf_example());
    printf("%d\n", null_example());
    return 0;
}
