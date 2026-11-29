/*
 * ============================================================================
 * L04 sections.c —— 观察不同变量被放进 ELF 的哪个“节(section)”
 * ============================================================================
 *
 * 汇编(gcc -c)之后得到目标文件 .o，它是一个 ELF 文件，内部按“节”组织数据。
 * 本文件刻意定义各种存储类别的变量，编译后用 readelf/objdump/nm 就能看到：
 *
 *   .text    ：机器指令（函数代码）
 *   .rodata  ：只读数据（const 全局、字符串字面量）
 *   .data    ：已初始化的全局/静态变量（且初值非 0）
 *   .bss     ：未初始化（或初始化为 0）的全局/静态变量
 *
 * 关键区分：
 *   - .data 的内容要写进文件（初值必须保存）；
 *   - .bss 不占文件体积，只在加载时由 OS 清零（文件里只记“要多大”）。
 */

#include <stdio.h>

/* ---- 已初始化全局变量：进 .data ---- */
int g_init = 42;

/* ---- 未初始化全局变量：进 .bss（文件里不占空间） ---- */
int g_zero;

/* ---- static 全局变量：仍是 .data/.bss，但符号是“本地”的（小写 d/b） ---- */
static int s_init = 7;
static int s_zero;

/* ---- const 全局变量：进 .rodata（只读） ---- */
const int g_const = 100;

/* ---- 指针本身在 .data；它指向的字符串字面量 "hello" 在 .rodata ---- */
const char *g_str = "hello";

int add(int a, int b)
{
    return a + b;   /* 函数代码进 .text */
}

int main(void)
{
    /* 普通局部变量：在栈上，不属于任何“节”，运行时才出现 */
    int local = 5;

    /* static 局部变量：生命周期是“整个程序”，放在 .data（不在栈上！） */
    static int st_local = 9;
    static int st_local_zero;

    printf("g_init=%d g_zero=%d s_init=%d s_zero=%d\n",
           g_init, g_zero, s_init, s_zero);
    printf("g_const=%d g_str=%s local=%d st=%d\n",
           g_const, g_str, local, st_local + st_local_zero);
    printf("add(2,3)=%d\n", add(2, 3));

    return 0;
}
