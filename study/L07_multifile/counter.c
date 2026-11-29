/*
 * ============================================================================
 * L07 counter.c —— 演示 static 的“文件作用域/内部链接”
 * ============================================================================
 *
 * 这里有两个层级的名字：
 *   1) 对外接口 counter_inc / counter_get：全局符号（T），别的 .c 能调用。
 *   2) 本文件私有的 counter / internal_calls / log_inc：
 *      用 static 修饰，符号是【本地】的（b/t），别的 .c 链接时看不到、也引用不到。
 *
 * 这正是 C 实现“模块封装”的方式：把不想暴露的状态/函数用 static 藏起来。
 */

#include "app.h"

/* static 全局变量：只在本文件可见，符号类型是 b（.bss 里的本地符号） */
static int counter = 0;
static int internal_calls = 0;

/* static 函数：只在本文件可见，符号类型是 t（本地代码） */
static void log_inc(void)
{
    internal_calls++;   /* 内部统计，外部看不见 */
}

/* 对外函数：全局符号 T */
void counter_inc(void)
{
    counter++;
    log_inc();
}

/* 对外函数：全局符号 T */
int counter_get(void)
{
    return counter;   /* 外部只能通过这个接口读到 counter */
}
