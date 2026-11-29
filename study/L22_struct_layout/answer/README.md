# L22 练习参考答案

## 练习 1：手算并验证

```c
#include <stdio.h>
#include <stddef.h>

struct S {
    char   a;
    double d;
    int    i;
};

int main(void)
{
    printf("sizeof=%zu align=%zu\n", sizeof(struct S), _Alignof(struct S));
    printf("a@%zu d@%zu i@%zu\n",
           offsetof(struct S, a), offsetof(struct S, d), offsetof(struct S, i));
    return 0;
}
```

手算过程：

- `a` 对齐 1 → offset 0，占 1 字节；
- `d` 对齐 8 → 下一个 8 的倍数是 8，所以 1..7 是 padding，`d@8`；
- `i` 对齐 4 → `d` 占 8..15，`i@16`；
- 总大小要对齐到最大对齐 8：`16+4=20`，补到 24。

本机输出应为：`sizeof=24 align=8`，`a@0 d@8 i@16`。

## 练习 2：重排到最小

```c
struct T {
    double d;   /* @0  */
    int    i;   /* @8  */
    char   a;   /* @12 */
};              /* @13..15 padding，总 16 */
```

原则：**按对齐值从大到小排列**，通常 padding 最少。
本结构体从 24 字节降到 16 字节。

## 练习 3：为什么 `memcmp` 不可靠

```c
struct Bad s1, s2;
memset(&s1, 0, sizeof s1);
memset(&s2, 0, sizeof s2);
s1.a = s2.a = 1;
s1.b = s2.b = 2;
s1.c = s2.c = 3;
/* 逻辑上 s1 == s2，但 memcmp 仍可能不等，因为 padding 内容可能不同 */
```

padding 字节不是结构体语义的一部分，它们的值取决于之前内存里的残留内容。
`memcmp` 按字节比较，会把 padding 也算进去，于是可能误判。
正确做法：逐字段比较，或先 `memset` 清零（但这只是让 padding 相同，不是通用解法）。
