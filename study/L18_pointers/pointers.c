/*
 * ============================================================================
 * L18 pointers.c —— 指针的本质：一个存地址的变量
 * ============================================================================
 *
 * 指针（pointer）就是“一个变量，它的值是另一个对象的地址”。
 *
 *   int x = 42;      x 是一个 int 对象，有自己的地址 &x
 *   int *p = &x;     p 是一个指针对象，里面存的是 &x
 *   *p              解引用：顺着 p 里存的地址，访问那个 int
 *
 * 关键点：
 *   - 指针本身也占内存（x86-64 上 8 字节）。
 *   - 指针的类型决定“解引用时读几个字节、怎么解释”。
 *   - 指针算术按“所指类型的大小”缩放，不是按字节。
 *   - NULL 是空指针，解引用它是未定义行为（通常段错误）。
 *   - void* 可以存任意对象地址，但不能直接解引用。
 */

#include <stdio.h>
#include <stddef.h>   /* ptrdiff_t */

int main(void)
{
    printf("==== & 与 * ====\n");
    int x = 42;
    int *p = &x;          /* p 指向 x */

    printf("x  = %d\n", x);
    printf("&x = %p   (x 的地址)\n", (void *)&x);
    printf("p  = %p   (p 里存的值，正是 &x)\n", (void *)p);
    printf("*p = %d   (顺着地址访问)\n", *p);

    *p = 100;             /* 通过指针修改 x */
    printf("执行 *p=100 后 x = %d\n", x);

    printf("\n==== 指针算术按类型缩放 ====\n");
    int a[4] = {10, 20, 30, 40};
    int *q = a;           /* 数组名退化为首元素地址 */
    printf("a = %p, &a[0] = %p, q = %p\n",
           (void *)a, (void *)&a[0], (void *)q);

    for (int i = 0; i < 4; i++) {
        printf("q+%d = %p, *(q+%d) = %d\n",
               i, (void *)(q + i), i, *(q + i));
    }
    /* q+1 的字节地址比 q 大 sizeof(int)=4，而不是 1 */
    printf("(char*)(q+1) - (char*)q = %td 字节\n",
           (char *)(q + 1) - (char *)q);

    printf("\n==== 指针的大小 ====\n");
    printf("sizeof(int)   = %zu\n", sizeof(int));
    printf("sizeof(int *) = %zu   (指针自身大小)\n", sizeof(int *));
    printf("sizeof(char*)= %zu\n", sizeof(char *));
    printf("sizeof(void*)= %zu\n", sizeof(void *));

    printf("\n==== NULL 与 void* ====\n");
    int *np = NULL;
    printf("NULL 指针 = %p\n", (void *)np);
    /* 千万不要在这里写 *np：解引用 NULL 是未定义行为 */

    void *vp = &x;        /* void* 可存放任意对象地址 */
    int *back = (int *)vp;
    printf("经 void* 转回后 *back = %d\n", *back);

    return 0;
}
