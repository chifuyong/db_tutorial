/*
 * ============================================================================
 * L20 ptr_advanced.c —— 多级指针、函数指针、const 指针
 * ============================================================================
 *
 * 1) 多级指针：int** 指向“一个 int* 变量”。
 *    pp -> p -> x
 *
 * 2) const 的位置决定“谁不能改”：
 *      const int *p      / int const *p   -> 不能通过 p 改 *p（指向的内容只读）
 *      int * const p                       -> p 本身不能改（指针常量）
 *      const int * const p                 -> 两者都不能改
 *
 * 3) 函数指针：int (*f)(int,int) 可以指向同签名的函数，
 *    也可以放进数组当“分发表”（很常用）。
 */

#include <stdio.h>

/* 函数指针类型别名：binop 是“收两个 int、返回 int”的函数指针 */
typedef int (*binop)(int, int);

static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static int mul(int a, int b) { return a * b; }

/* 用函数指针数组做分发表 */
static void apply_all(binop *ops, const char **names, int n, int a, int b)
{
    for (int i = 0; i < n; i++) {
        printf("%s(%d, %d) = %d\n", names[i], a, b, ops[i](a, b));
    }
}

int main(void)
{
    printf("==== 多级指针 ====\n");
    int x = 10;
    int *p = &x;
    int **pp = &p;

    printf("x = %d, *p = %d, **pp = %d\n", x, *p, **pp);
    printf("&x = %p, p = %p, &p = %p, pp = %p\n",
           (void *)&x, (void *)p, (void *)&p, (void *)pp);

    **pp = 20;    /* 顺着两级指针改 x */
    printf("执行 **pp = 20 后 x = %d\n", x);

    printf("\n==== const 指针的四种写法 ====\n");
    int y = 1, z = 2;

    const int *pc = &y;        /* 指向 const int：*pc 不能改 */
    int * const cp = &y;       /* const 指针：cp 不能改 */
    const int * const cpc = &y;/* 两者都不能改 */

    pc = &z;                   /* 可以改指向 */
    *cp = 5;                   /* 可以改内容 */
    /* *pc = 9;  // 编译错误：*pc 只读 */
    /* cp = &z;  // 编译错误：cp 只读 */

    printf("y = %d, z = %d\n", y, z);
    printf("*pc = %d（现在指向 z）, *cp = %d, *cpc = %d\n", *pc, *cp, *cpc);

    printf("\n==== 函数指针 ====\n");
    binop f = add;
    printf("f(2, 3) = %d\n", f(2, 3));

    binop table[] = { add, sub, mul };
    const char *names[] = { "add", "sub", "mul" };
    apply_all(table, names, 3, 7, 2);

    return 0;
}
