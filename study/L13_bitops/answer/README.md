# L13 练习参考答案

## 练习 1：四个位操作

```c
#include <stdio.h>
#include <stdint.h>

static uint32_t set_bit(uint32_t x, unsigned n)    { return x |  (1u << n); }
static uint32_t clear_bit(uint32_t x, unsigned n)  { return x & ~(1u << n); }
static int      test_bit(uint32_t x, unsigned n)   { return (x >> n) & 1u; }
static uint32_t toggle_bit(uint32_t x, unsigned n) { return x ^  (1u << n); }

int main(void)
{
    uint32_t x = 0;
    unsigned n = 3;

    printf("start  = 0x%08x\n", x);
    x = set_bit(x, n);    printf("set    = 0x%08x\n", x);  /* 0x8 */
    printf("test   = %d\n", test_bit(x, n));               /* 1 */
    x = toggle_bit(x, n); printf("toggle = 0x%08x\n", x);  /* 0x0 */
    x = set_bit(x, n);
    x = clear_bit(x, n);  printf("clear  = 0x%08x\n", x);  /* 0x0 */
    return 0;
}
```

关键：`~` 会连同高位一起取反，但 `x & ~(1u<<n)` 只清掉目标位，其余位保持原样。

## 练习 2：判断 2 的幂

```c
int is_power_of_two(uint32_t x)
{
    return x != 0 && (x & (x - 1)) == 0;
}
```

原理：2 的幂在二进制里只有一个 1，例如 `8 = 0b1000`；`x-1 = 0b0111`，
两者按位与为 0。必须排除 `x == 0`（否则 `0 & (0-1)` 也等于 0）。

## 练习 3：取第 2 个字节

```c
uint32_t x = 0x12345678u;
uint32_t b = (x >> 16) & 0xffu;   /* 0x34 */
printf("byte2 = 0x%02x\n", b);
```

`x >> 16` 把 bits 16–23 移到最低字节，再用 `& 0xff` 屏蔽掉更高位，得到 `0x34`。
