/*
 * T05 crash.c —— 故意崩溃，练习“崩溃现场分析”
 *
 * 用法： ./crash.out <null|oob>
 *   null : 解引用空指针 -> SIGSEGV
 *   oob  : 数组越界写，可能破坏栈/触发段错误
 */
#include <stdio.h>
#include <string.h>

typedef struct {
    int  id;
    char name[16];
} Item;

__attribute__((noinline))
static void crash_null(void)
{
    Item *p = NULL;
    p->id = 42;          /* 解引用空指针 */
    printf("%d\n", p->id);
}

__attribute__((noinline))
static void crash_oob(void)
{
    int a[4] = { 1, 2, 3, 4 };
    for (int i = 0; i < 100000; i++) {
        a[i] = i;        /* 越界写 */
    }
    printf("%d\n", a[0]);
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s <null|oob>\n", argv[0]);
        return 1;
    }
    if (strcmp(argv[1], "null") == 0) {
        crash_null();
    } else if (strcmp(argv[1], "oob") == 0) {
        crash_oob();
    } else {
        fprintf(stderr, "unknown mode: %s\n", argv[1]);
        return 1;
    }
    return 0;
}
