/*
 * ============================================================================
 * L07 main.c —— 多文件工程的“使用者”
 * ============================================================================
 *
 * 它只 include app.h（声明），不 include 任何 .c。
 * 编译出的 main.o 里，counter_inc / counter_get / helper / helper_value / printf
 * 都是 U（未定义），由链接器在其它 .o 里找到定义后接起来。
 */

#include <stdio.h>
#include "app.h"

int main(void)
{
    counter_inc();   /* 改的是 counter.c 内部私有的 counter */
    counter_inc();

    printf("counter=%d helper=%d helper_value=%d\n",
           counter_get(),   /* 通过接口读私有状态 */
           helper(),        /* helper 内部再调用 counter_get */
           helper_value);   /* 直接用 extern 声明的全局变量 */

    return 0;
}
