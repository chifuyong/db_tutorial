/* T07 elfdemo.c —— 给 binutils 工具观察用的小程序 */
#include <stdio.h>

int         g_init = 42;              /* .data */
int         g_zero;                   /* .bss */
const char *g_msg = "hello binutils"; /* 指针在 .data.rel.*, 字面量在 .rodata */

static int helper(int x)
{
    return x * 2;
}

int main(void)
{
    printf("%d %s\n", helper(g_init), g_msg);
    return 0;
}
