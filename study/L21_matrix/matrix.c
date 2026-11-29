/*
 * ============================================================================
 * L21 matrix.c —— 二维数组、数组指针、指针数组
 * ============================================================================
 *
 * 二维数组 int a[ROWS][COLS] 在内存里是【一维连续】的“行优先(row-major)”布局：
 *   a[0][0] a[0][1] a[0][2] a[1][0] a[1][1] a[1][2]
 *
 * 两个极易混淆的类型：
 *   int (*p)[COLS]   数组指针：p 指向“一整行”（含 COLS 个 int）
 *   int *q[COLS]     指针数组：q 是一个数组，每个元素是 int*
 *
 * 它们内存布局完全不同：
 *   - 二维数组：整块连续，行与行紧挨；
 *   - 指针数组：一堆指针，各自指向别处（可能不连续）。
 */

#include <stdio.h>

#define ROWS 2
#define COLS 3

/* 形参 int m[ROWS][COLS] 实际是 int (*m)[COLS]：指向一行的指针 */
static void print_matrix(int m[ROWS][COLS])
{
    printf("函数内 sizeof(m) = %zu（是指针，不是整块数组）\n", sizeof m);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", m[i][j]);
        }
        printf("\n");
    }
}

int main(void)
{
    int a[ROWS][COLS] = { {1, 2, 3}, {4, 5, 6} };

    printf("==== 大小 ====\n");
    printf("sizeof(a)        = %zu  (ROWS*COLS*sizeof(int))\n", sizeof a);
    printf("行数             = %zu\n", sizeof a / sizeof a[0]);
    printf("列数             = %zu\n", sizeof a[0] / sizeof a[0][0]);
    printf("元素总数         = %zu\n", sizeof a / sizeof a[0][0]);

    printf("\n==== 地址：整块连续 ====\n");
    printf("&a       = %p\n", (void *)&a);
    printf("a        = %p\n", (void *)a);
    printf("a[0]     = %p\n", (void *)a[0]);
    printf("&a[0][0] = %p\n", (void *)&a[0][0]);
    printf("&a[1][0] = %p  (比 a[0][0] 大 %zu 字节)\n",
           (void *)&a[1][0],
           (size_t)((char *)&a[1][0] - (char *)&a[0][0]));

    printf("\n==== 下标与指针算术 ====\n");
    printf("a[1][2]           = %d\n", a[1][2]);
    printf("*(*(a+1)+2)       = %d\n", *(*(a + 1) + 2));
    printf("*((int*)a + 1*COLS + 2) = %d\n", *((int *)a + 1 * COLS + 2));

    printf("\n==== 数组指针 int (*p)[COLS] ====\n");
    int (*rowp)[COLS] = a;      /* 指向第一行 */
    printf("rowp[1][0] = %d\n", rowp[1][0]);
    printf("rowp      = %p\n", (void *)rowp);
    rowp++;                     /* 前进一整行：COLS*sizeof(int)=12 字节 */
    printf("rowp++ 后 rowp[0][0] = %d\n", rowp[0][0]);

    printf("\n==== 指针数组 int *q[] ====\n");
    int r0[COLS] = { 7, 8, 9 };
    int r1[COLS] = { 10, 11, 12 };
    int *q[2] = { r0, r1 };     /* q 是数组，元素是 int* */
    printf("q[0]=%p q[1]=%p（两个不同数组，未必连续）\n",
           (void *)q[0], (void *)q[1]);
    printf("q[1][2] = %d\n", q[1][2]);

    printf("\n==== 把二维数组传给函数 ====\n");
    print_matrix(a);

    return 0;
}
