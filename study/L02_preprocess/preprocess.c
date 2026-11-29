/*
 * ============================================================================
 * L02 preprocess.c —— 预处理阶段演示
 * ============================================================================
 *
 * 关键认知：预处理（gcc -E）只做“文本层面”的事：
 *   - 把 #include 的头文件内容原样粘贴进来
 *   - 把 #define 宏按规则做文本替换 / 拼接 / 字符串化
 *   - 按 #if / #ifdef 选择保留哪些代码
 *
 * 它【不产生机器码，也不产生任何内存布局】。
 * 宏不是变量：没有类型、没有地址、没有存储区、没有生命周期。
 */

#include <stdio.h>     /* 系统头文件：预处理时整份粘贴进来 */
#include "config.h"    /* 本地头文件：里面用了 include guard 卫哨 */
#include "config.h"    /* 再 include 一次：会被卫哨挡住，不会重复展开 */

/* 1) 对象式宏：预处理阶段把下面所有 PI 替换成这串数字 */
#define PI 3.14159265358979323846

/* 2) 函数式宏：每个参数都要加括号，整体也要加括号（原因见 macros_pitfall.c） */
#define SQUARE(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* 3) 字符串化 #：把宏参数原样变成字符串字面量 */
#define STR(x) #x
/* 4) 间接字符串化：先让参数展开，再字符串化 */
#define XSTR(x) STR(x)

/* 5) 记号拼接 ##：把两个记号粘成一个新记号（这里是变量名） */
#define CONCAT(a, b) a##b

/* 6) 条件编译开关：改成 0 再编译，下面 #if 分支就变了 */
#define DEBUG 1

int main(void)
{
    /* 预处理后这一行会变成： int var1 = 10;  —— 名字是“拼”出来的 */
    int CONCAT(var, 1) = 10;

    printf("PI              = %f\n", PI);
    printf("SQUARE(1 + 2)   = %d\n", SQUARE(1 + 2));  /* ((1+2)*(1+2)) = 9 */
    printf("MAX(3, 7)       = %d\n", MAX(3, 7));
    printf("STR(PI)         = %s\n", STR(PI));        /* 只字符串化，不展开 -> "PI" */
    printf("XSTR(PI)        = %s\n", XSTR(PI));       /* 先展开 PI 再字符串化 -> "3.14..." */
    printf("var1            = %d\n", var1);

    /* 编译器预定义宏（不是我们定义的，是 gcc 内建的） */
    printf("__STDC_VERSION__= %ld\n", __STDC_VERSION__);
    printf("__VERSION__     = %s\n", __VERSION__);
    printf("__FILE__        = %s\n", __FILE__);
    printf("__LINE__        = %d\n", __LINE__);       /* 当前行号，预处理器填进来 */

    /* 条件编译：DEBUG 为真才编译下面这一段 */
#if DEBUG
    printf("调试模式开启\n");
#else
    printf("调试模式关闭\n");
#endif

    return 0;
}
