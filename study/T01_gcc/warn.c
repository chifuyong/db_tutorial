/* T01 warn.c —— 故意留一个未使用变量，用来演示 -Wall/-Werror */
#include <stdio.h>

int main(void)
{
    int unused = 0;   /* -Wall 会警告：unused variable */
    printf("hi\n");
    return 0;
}
