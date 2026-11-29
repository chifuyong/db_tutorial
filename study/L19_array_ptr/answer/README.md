# L19 练习参考答案

## 练习 1：指针遍历求和

```c
#include <stddef.h>

int sum(const int *a, size_t n)
{
    int s = 0;
    for (size_t i = 0; i < n; i++) {
        s += a[i];        /* 等价于 *(a + i) */
    }
    return s;
}
```

也可以写成 `while (n--) s += *a++;`，效果相同（`const int *` 仍可移动指针本身，只是不能改所指内容）。

## 练习 2：双指针原地反转

```c
#include <stdio.h>
#include <stddef.h>

void reverse(int *a, size_t n)
{
    int *left = a;
    int *right = a + n - 1;
    while (left < right) {
        int t = *left;
        *left = *right;
        *right = t;
        left++;
        right--;
    }
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5};
    reverse(a, 5);
    for (size_t i = 0; i < 5; i++) printf("%d ", a[i]);   /* 5 4 3 2 1 */
    printf("\n");
    return 0;
}
```

`left < right` 比较的是同一数组内的指针，合法；当两者相遇或交错时停止。

## 练习 3：函数里 sizeof 为什么是 8

```c
void f(int a[10]) { sizeof(a); }   /* 8 */
```

形参 `int a[10]` 在编译时被调整为 `int *a`，函数只知道“有个指针”，不知道数组有多长。
所以要这样改：

```c
void f(int *a, size_t n) { /* 用 n 表示元素个数 */ }
```

或者把“指针 + 长度”打包进结构体一起传：

```c
struct slice { int *data; size_t len; };
```
