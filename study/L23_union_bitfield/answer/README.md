# L23 练习参考答案

## 练习 1：用 union 看 float 的字节

```c
#include <stdio.h>

int main(void)
{
    union {
        float f;
        unsigned char b[4];
    } u;

    u.f = 1.0f;
    printf("float 1.0f 的字节: ");
    for (int i = 0; i < 4; i++) {
        printf("%02x ", u.b[i]);
    }
    printf("\n");
    return 0;
}
```

本机（小端）输出：

```text
float 1.0f 的字节: 00 00 80 3f
```

与 L10 的 `memcpy` 做法结果一致；union 只是另一种“同一块内存换视角”的写法。

## 练习 2：IPv4 首字节

```c
#include <stdio.h>
#include <string.h>

struct IPv4FirstByte {
    unsigned int version : 4;   /* 高 4 位 */
    unsigned int ihl     : 4;   /* 低 4 位 */
};

int main(void)
{
    struct IPv4FirstByte v;
    memset(&v, 0, sizeof v);
    v.version = 4;
    v.ihl = 5;

    unsigned char raw;
    memcpy(&raw, &v, 1);
    printf("raw = 0x%02x\n", raw);   /* 本机: 0x45 */
    return 0;
}
```

版本 4、首部长度 5 对应 IPv4 首字节 `0x45`。
但注意：这个结果依赖位域布局，**真实协议解析应使用移位/掩码**，例如
`(raw >> 4) & 0xF` 取 version、`raw & 0xF` 取 ihl。

## 练习 3：`raw = 0x0000092d` 的来历

各位段（本机布局）：

```text
a=1        占 bit0      -> 1      << 0  = 0x00000001
b=2 (0b10) 占 bit1..2   -> 2      << 1  = 0x00000004
c=5 (0b101)占 bit3..5   -> 5      << 3  = 0x00000028
d=9 (0b1001)占 bit8..11 -> 9      << 8  = 0x00000900
```

相加：

```text
0x00000001 + 0x00000004 + 0x00000028 + 0x00000900 = 0x0000092d
```

无名位域 `: 2` 占 bit6..7，值为 0，所以不影响结果。
再次强调：这个“位怎么排”是 GCC/x86-64 的实现，换编译器可能需要重新验证。
