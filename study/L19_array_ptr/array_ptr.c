/*
 * ============================================================================
 * L19 array_ptr.c —— 数组与指针的等价与差异
 * ============================================================================
 *
 * 两条核心事实：
 *   1) 在表达式里，数组名会“退化”为首元素地址：a == &a[0]
 *   2) 下标运算本质是指针算术：a[i] == *(a + i)
 *
 * 但数组不是指针：
 *   - sizeof(数组) = 整个数组的字节数；
 *   - sizeof(指针) = 8（x86-64）；
 *   - 数组名不能被赋值（它不是左值），指针可以。
 *
 * 把数组传给函数时，形参其实是“指针”，数组长度信息会丢失。
 */

#include <stdio.h>
#include <stddef.h>

/* 形参 a 看起来是数组，实际退化成 int* */
void print_array(int *a, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

/* 即使写成 int a[10]，sizeof 得到的也是指针大小！ */
void show_sizeof_param(int a[10])
{
    printf("函数内 sizeof(a) = %zu（其实是指针大小）\n", sizeof a);
}

int main(void)
{
    int a[5] = {1, 2, 3, 4, 5};

    printf("==== 数组 vs 指针的大小 ====\n");
    printf("sizeof(a)          = %zu  (5 个 int)\n", sizeof a);
    printf("元素个数           = %zu\n", sizeof a / sizeof a[0]);
    printf("sizeof(&a[0])      = %zu  (指针)\n", sizeof(&a[0]));

    printf("\n==== 数组名退化为首元素地址 ====\n");
    int *p = a;
    printf("a       = %p\n", (void *)a);
    printf("&a[0]   = %p\n", (void *)&a[0]);
    printf("p       = %p\n", (void *)p);
    printf("a == &a[0] ? %d\n", a == &a[0]);

    printf("\n==== 下标就是指针算术 ====\n");
    printf("a[2]   = %d\n", a[2]);
    printf("*(a+2) = %d\n", *(a + 2));
    printf("p[2]   = %d\n", p[2]);
    printf("*(p+2) = %d\n", *(p + 2));
    printf("2[a]   = %d  (合法但别这么写: 等价 *(2+a))\n", 2[a]);

    printf("\n==== 地址步长 ====\n");
    printf("&a[0]   = %p\n", (void *)&a[0]);
    printf("a + 1   = %p  (+%zu 字节)\n",
           (void *)(a + 1), sizeof(int));
    /* &a 的类型是 int(*)[5]（指向整个数组），+1 会跳过整个数组 20 字节 */
    printf("&a + 1 跳过 %td 字节（整个数组）\n",
           (char *)(&a + 1) - (char *)&a);

    printf("\n==== 指针差（同一数组内）====\n");
    int *first = &a[0];
    int *last  = &a[4];
    int *end   = a + 5;   /* 末尾后一个：允许“形成”，但不允许解引用 */
    printf("last - first = %td\n", last - first);
    printf("end  - a     = %td\n", end - a);

    printf("\n==== 传给函数后数组退化 ====\n");
    print_array(a, 5);
    int b[10] = {0};
    show_sizeof_param(b);

    printf("\n==== 用指针遍历字符串 ====\n");
    char s[] = "hello";
    for (char *q = s; *q != '\0'; q++) {
        putchar(*q);
    }
    putchar('\n');

    return 0;
}
