/* T03 debug.c —— gdb 基础练习的小程序 */
#include <stdio.h>

static int add(int a, int b)
{
    int s = a + b;
    return s;
}

int main(void)
{
    int x = 3;
    int y = 4;
    int z = add(x, y);

    for (int i = 0; i < 3; i++) {
        z += i;
    }

    printf("z = %d\n", z);
    return 0;
}
