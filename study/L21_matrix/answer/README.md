# L21 练习参考答案

## 练习 1：线性遍历求和

```c
#include <stdio.h>

#define ROWS 2
#define COLS 3

int main(void)
{
    int a[ROWS][COLS] = { {1,2,3}, {4,5,6} };
    int s = 0;
    for (int i = 0; i < ROWS * COLS; i++) {
        s += ((int *)a)[i];       /* 依赖行优先连续布局 */
    }
    printf("sum = %d\n", s);      /* 21 */
    return 0;
}
```

二维数组是连续的，所以可以退化成 `int*` 线性访问；`((int*)a)[i]` 等价于 `a[i/COLS][i%COLS]`。

## 练习 2：求某行之和

```c
#define COLS 3

int sum_row(int (*m)[COLS], int row)
{
    int s = 0;
    for (int j = 0; j < COLS; j++) {
        s += m[row][j];
    }
    return s;
}
```

形参 `int (*m)[COLS]` 是“数组指针”，`m[row]` 得到第 row 行（`int*`），
再 `[j]` 取该行第 j 个元素。

## 练习 3：数组指针 vs 指针数组

```c
int (*p)[3];   /* 数组指针：p 指向 int[3]，p+1 走 12 字节 */
int *q[3];     /* 指针数组：q 是 3 个 int*，sizeof(q)=24 */
```

- `int (*p)[3]`：适合遍历/传递二维数组（行连续）。
- `int *q[3]`：适合“每行长度不同”的锯齿数组，或字符串表，例如：

```c
const char *names[3] = { "Alice", "Bob", "Carol" };
```

这里 `names` 是“3 个 `const char*` 的数组”，每个字符串可以长度不同、位于不同位置。
