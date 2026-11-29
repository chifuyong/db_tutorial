/*
 * ============================================================================
 * L24 storage.c —— 存储类别、作用域、生命周期、链接属性
 * ============================================================================
 *
 * 四个容易混的概念：
 *   作用域(scope)     ：名字在代码的哪段“看得见”
 *   生命周期(lifetime)：对象在运行时“活多久”
 *   存储期(storage duration)：静态 / 自动 / 动态
 *   链接属性(linkage) ：别的翻译单元能不能用这个名字（外部/内部/无）
 *
 * 关键字：
 *   auto     ：自动存储期（局部变量默认就是它，C 里几乎不用写）
 *   static   ：文件作用域 -> 内部链接；块作用域 -> 静态存储期（只初始化一次）
 *   extern   ：声明“别处有定义”，不分配存储
 *   register ：建议放寄存器（C11 只是提示，且不能取地址）
 */

#include <stdio.h>

/* 文件作用域 + 外部链接：别的 .c 可用 extern 引用 */
int g = 1;

/* 文件作用域 + 内部链接：只有本文件可见 */
static int sg = 2;

/* extern 声明 + 本文件随后定义（也可以放到别的 .c） */
extern int eg;
int eg = 3;

/* static 函数：内部链接，只有本文件能调用 */
static int file_helper(void)
{
    return 42;
}

/* 演示 auto 与 static 局部变量的生命周期差异 */
static void counter_demo(void)
{
    int auto_local = 0;            /* 自动存储：每次进入函数重新初始化 */
    static int static_local = 0;   /* 静态存储：只初始化一次，函数返回也不销毁 */

    auto_local++;
    static_local++;

    printf("auto_local = %d, static_local = %d\n", auto_local, static_local);
}

int main(void)
{
    printf("==== 自动 vs 静态局部变量 ====\n");
    for (int i = 0; i < 3; i++) {
        counter_demo();
    }

    printf("\n==== 作用域与遮蔽 ====\n");
    printf("外层 g = %d\n", g);
    {
        int g = 100;               /* 块作用域，遮蔽了全局 g */
        printf("内层 g = %d（遮蔽全局）\n", g);
    }
    printf("回到外层 g = %d\n", g);

    printf("\n==== 链接属性 ====\n");
    printf("g=%d  sg=%d  eg=%d\n", g, sg, eg);
    printf("file_helper() = %d（static 函数，仅本文件可见）\n", file_helper());

    printf("\n==== register（只是提示，且不能取地址）====\n");
    register int r = 5;
    printf("register r = %d\n", r);

    return 0;
}
