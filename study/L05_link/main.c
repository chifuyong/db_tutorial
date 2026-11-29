/*
 * ============================================================================
 * L05 main.c —— 使用“别处定义”的一侧
 * ============================================================================
 *
 * main.c 只 include 头文件，所以它“知道” add/mul/math_calls 的声明，
 * 但并不知道它们在哪、有没有被定义。
 *
 * 编译成 main.o 后：
 *   - main 是 T（本文件定义）
 *   - add / mul / math_calls / printf 都是 U（未定义），
 *     并在 .rela.text 里留下“重定位项”，等链接器填地址（L05 重点）。
 */

#include <stdio.h>
#include "math_utils.h"

int main(void)
{
    int x = add(2, 3);       /* 调用别处的 add */
    int y = mul(x, 4);       /* 调用别处的 mul */

    /* math_calls 也是别处定义的全局变量 */
    printf("x=%d y=%d calls=%d\n", x, y, math_calls);

    return 0;
}
