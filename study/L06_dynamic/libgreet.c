/*
 * ============================================================================
 * L06 libgreet.c —— 将被编译成共享库 libgreet.so
 * ============================================================================
 *
 * 共享库（shared object, .so）的特点：
 *   - 编译时要加 -fPIC（位置无关代码），这样它可以被映射到进程地址空间的任意位置；
 *   - 链接时要加 -shared；
 *   - 多个进程可以共享同一份物理内存里的库代码。
 *
 * 注意：greet 用了 printf，所以 libgreet.so 自己也会依赖 libc。
 */

#include <stdio.h>
#include "greet.h"

void greet(const char *name)
{
    printf("Hello, %s!\n", name);
}
