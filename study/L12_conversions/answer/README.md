# L12 练习参考答案

## 练习 1：三个转换

```c
printf("%u\n", (unsigned char)300);   /* 300 mod 256 = 44 */
printf("%u\n", (unsigned char)-1);    /* 取低 8 位，全 1 = 255 */
printf("%d\n", (signed char)128);     /* 本平台：最高位为符号位 -> -128 */
```

本机实测：

```text
44 255 -128
```

- `300 = 0x12c`，低 8 位 `0x2c = 44`。
- `-1 = 0xffffffff`，低 8 位 `0xff = 255`（unsigned 解释）。
- `128 = 0x80`，作为 8 位有符号数，`0x80` 是 `-128`。

## 练习 2：`size_t` 循环下溢

```c
for (size_t i = 10; i >= 0; i--) { ... }
```

`size_t` 是**无符号**类型。`i` 减到 `0` 后再执行 `i--` 不会变成 `-1`，
而是回绕成 `SIZE_MAX`（本机 `2^64-1 = 18446744073709551615`）。
条件 `i >= 0` 对无符号数永远成立，于是死循环。

正确写法之一：

```c
for (size_t i = 11; i-- > 0; ) { ... }   /* 先判断再减，到 0 结束 */
```

## 练习 3：对齐与 padding 预告

```c
printf("int=%zu double=%zu char[3]=%zu\n",
       _Alignof(int), _Alignof(double), _Alignof(char[3]));
```

本机输出：

```text
int=4 double=8 char[3]=1
```

结构体里，编译器要让每个成员都满足自己的对齐要求。例如：

```c
struct S { char c; int i; };   /* 不是 1+4=5 字节 */
```

`i` 需要 4 字节对齐，所以 `c` 后面会插入 3 字节 **padding**，
`sizeof(struct S)` 通常是 8。这就是 L22 要深入的内容。
