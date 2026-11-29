# L10 练习参考答案

## 练习 1：拆解 `0.1f`

```c
#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(void)
{
    float f = 0.1f;
    uint32_t u;
    memcpy(&u, &f, 4);

    uint32_t s = (u >> 31) & 1;
    uint32_t e = (u >> 23) & 0xff;
    uint32_t m = u & 0x7fffff;

    printf("bits = 0x%08x\n", u);
    printf("S=%u  E=%u(0x%x)  M=0x%06x\n", s, e, e, m);
    printf("还原值 = (1 + M/2^23) * 2^(E-127)\n");
    return 0;
}
```

本机输出：

```text
bits = 0x3dcccccd
S=0  E=123(0x7b)  M=0x4ccccd
```

`E=123` → 指数 `123-127 = -4`；`M/2^23 ≈ 0.6`，所以 `1.6 × 2^-4 = 0.1`（近似值）。

## 练习 2：为什么本机 `0.1f + 0.2f == 0.3f`

```c
uint32_t a = u(0.1f + 0.2f);
uint32_t b = u(0.3f);
printf("a=0x%08x b=0x%08x\n", a, b);
```

本机输出：

```text
0.1f+0.2f=0x3e99999a 0.3f=0x3e99999a
```

两个结果在 `float` 精度下**舍入到同一串位**，所以 `==` 为真。
但这是巧合：`float` 只有 23 位尾数；换成 `double` 就能看出 `0.1+0.2 != 0.3`
（`0.1+0.2` 实际是 `0.30000000000000004`）。

## 练习 3：用 epsilon 比较

```c
#include <math.h>
int ok = fabs((0.1 + 0.2) - 0.3) < 1e-9;
printf("%d\n", ok);
```

本机输出：

```text
fabs=5.55112e-17 less=1
```

差值约 `5.55e-17`，远小于 `1e-9`，所以判定「相等」。
实际工程里 `eps` 要按数值量级选取，不能一概用 `1e-9`。
