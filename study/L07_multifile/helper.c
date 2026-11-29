/*
 * ============================================================================
 * L07 helper.c —— 定义另一个模块，并跨文件调用 counter_get
 * ============================================================================
 *
 * - helper_value 是全局变量：定义在这里（分配存储，符号 D）。
 * - helper 是全局函数：定义在这里（符号 T）。
 * - helper 内部调用了 counter.c 里的 counter_get（跨文件引用 -> 本文件里是 U）。
 */

#include "app.h"

/* 全局变量的“定义”：分配存储、可被别的文件通过 extern 使用 */
int helper_value = 100;

int helper(void)
{
    /* counter_get 定义在另一个文件 counter.c 里，这里是跨文件调用 */
    return helper_value + counter_get();
}
