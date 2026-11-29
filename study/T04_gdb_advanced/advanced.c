/* T04 advanced.c —— gdb 进阶：条件断点、watchpoint、commands、display */
#include <stdio.h>
#include <string.h>

typedef struct {
    int  id;
    char name[16];
} Item;

static int sum_to(int n)
{
    int s = 0;
    for (int i = 1; i <= n; i++) {
        s += i;
    }
    return s;
}

int main(void)
{
    int a[5] = { 1, 2, 3, 4, 5 };
    int total = 0;

    for (int i = 0; i < 5; i++) {
        total += a[i];
    }
    printf("total = %d\n", total);

    Item it = { 42, "widget" };
    Item *p = &it;
    printf("item = %d %s\n", p->id, p->name);

    printf("sum_to(10) = %d\n", sum_to(10));
    return 0;
}
