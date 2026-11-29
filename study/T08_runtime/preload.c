/*
 * T08 preload.c —— 演示 LD_PRELOAD 函数插桩（interposition）
 *
 * 编译成 libpreload.so 后，用
 *   LD_PRELOAD=./libpreload.so ./io_demo.out
 * 运行，程序里的 puts 会被替换成这里的版本。
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>

int puts(const char *s)
{
    return printf("[preload puts] %s\n", s);
}
