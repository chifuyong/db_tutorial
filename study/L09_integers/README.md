# L09 · 整数的内存真相：sizeof / 补码 / 字节序 / 溢出

## 学习目标

- 记住各整型在 x86-64 Linux 上的**字节数**与取值范围。
- 看懂 **补码**：负数为什么是「取反加一」，`-1` 为什么是全 1。
- 用程序验证**字节序**（小端）。
- 分清：**无符号溢出（有定义）** vs **有符号溢出（未定义行为 UB）**。
- 理解**整型提升**：`unsigned char + unsigned char` 其实是用 `int` 在算。

## 前置知识

- L04：对象表示、`sizeof`；L08：栈/数据段。

## 1. 各整型的大小（本机 x86-64 Linux，LP64）

| 类型 | 字节 | 位数 | 范围 |
|---|---|---|---|
| `char` | 1 | 8 | `-128..127`（本平台 signed）或 `0..255` |
| `unsigned char` | 1 | 8 | `0..255` |
| `short` | 2 | 16 | `-32768..32767` |
| `int` | 4 | 32 | `-2^31..2^31-1` |
| `unsigned int` | 4 | 32 | `0..2^32-1` |
| `long` | 8 | 64 | 同 `long long`（Linux LP64） |
| `long long` | 8 | 64 | `-2^63..2^63-1` |
| 指针 `void *` | 8 | 64 | — |

> `long` 的大小是**平台相关**的：Linux/macOS 64 位是 8 字节（LP64），
> Windows 64 位是 4 字节（LLP64）。要定长请用 `int32_t/uint64_t`。

## 2. 补码：负数在内存里长什么样

`int` 用 32 位二进制补码表示：

```mermaid
packet-beta
title int（32 位补码）的位布局
0-30: "数值位（bit 0 是最低位）"
31: "符号位 S：0 正 / 1 负"
```

- 正数：就是普通二进制，符号位 0。
- 负数：**取绝对值的二进制，按位取反，再加 1**。
- `-1`：`000...001` 取反 `111...110` 加 1 → `111...111`（全 1）。

实测：

```text
int  -1 -> 0xffffffff
int  -2 -> 0xfffffffe
int -1 的字节  : ff ff ff ff
int -2 的字节  : fe ff ff ff
```

`0xffffffff` 当成 `unsigned` 是 `4294967295`，当成 `int` 是 `-1`——**同一串位，看你怎么解释**。

## 3. 字节序：多字节整数怎么摆

`0x01020304` 在内存中的 4 个字节（按地址从低到高）：

```mermaid
block-beta
  columns 4
  a["地址 +0<br/>0x04"]
  b["地址 +1<br/>0x03"]
  c["地址 +2<br/>0x02"]
  d["地址 +3<br/>0x01"]
```

- **小端（little-endian）**：低位字节放低地址（x86-64 就是这样）。
- **大端（big-endian）**：高位字节放低地址（部分 ARM/网络字节序）。

实测：

```text
0x01020304        : 04 03 02 01
```

## 4. 🧠 内存视角

| 对象 | 大小 | 对齐 | 存储区 | 说明 |
|---|---|---|---|---|
| `int v = 0x01020304` | 4 | 4 | 栈/数据段 | 小端存放为 `04 03 02 01` |
| `int n = -1` | 4 | 4 | 栈/数据段 | 补码全 1：`ff ff ff ff` |
| `uint8_t u` | 1 | 1 | 栈/数据段 | 无符号，`0..255` |
| 整型常量 | 4/8 | — | 通常进指令立即数或 `.rodata` | 由编译器决定 |

为什么用 `unsigned char*` 看字节？因为 C 标准允许 **`char`/`unsigned char`/`signed char` 别名任何对象**，
这是查看「对象表示」的合法方式（普通 `int*` 转 `char*` 再读是允许的；反过来不行）。

## 5. 溢出：一个定义良好，一个是 UB

- **无符号**：按 `2^N` 取模，**回绕**，标准保证。
  ```text
  UINT_MAX       = 4294967295
  UINT_MAX + 1   = 0
  ```
- **有符号**：溢出是**未定义行为**。编译器可以假设它不会发生。
  用 UBSan 实测：

```text
before: x = 2147483647
overflow.c:25:7: runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'
```

## 6. 整型提升

小于 `int` 的类型（`char`、`short`、`unsigned char`…）参与运算前会先被**提升为 `int`**（如果 `int` 能装下）：

```c
unsigned char a = 200, b = 100;
int sum = a + b;   /* 200 + 100 = 300，不会在 8 位里回绕成 44 */
```

实测 `a+b=300`。如果先强转回 `unsigned char`，才会截断。

## 7. 编译与观察

```bash
cd study/L09_integers

make            # integers.out + overflow_ubsan.out
make run        # 运行（溢出那个会被 UBSan 中止）
make inspect    # file + 运行 integers
```

## 8. 真实输出（本机实测）

```text
char        = 1
short       = 2
int         = 4
long        = 8
long long   = 8
void *      = 8

INT_MIN   = -2147483648, INT_MAX = 2147483647, UINT_MAX = 4294967295

int  -1 -> 0xffffffff
int  -2 -> 0xfffffffe
int -1 的字节  : ff ff ff ff

0x01020304        : 04 03 02 01

UINT_MAX + 1   = 0

uint8_t 200 -> int8_t -56, 0xc8
```

## 9. 常见坑

- **`sizeof` 返回 `size_t`（无符号）**：`sizeof(int) - 5` 会变成巨大的无符号数。
- **有符号溢出别依赖**：`INT_MAX + 1` 是 UB，优化后行为可能完全出乎意料。
- **`char` 是否带符号是实现定义的**：要明确用 `signed char` / `unsigned char`，别假设。
- **字节序影响序列化/网络传输**：网络字节序是大端，需要 `htonl/ntohl` 转换。
- **打印 `size_t` 用 `%zu`**，`int64_t` 用 `PRId64`（`<inttypes.h>`），别乱用 `%d`。

## 10. 练习（答案在 `answer/`）

1. 把 `0x11223344` 存进 `uint32_t`，用 `unsigned char*` 打印 4 个字节，判断本机字节序。
2. 用 UBSan 编译下面代码，观察报错；再把 `int` 改成 `unsigned int`，观察结果：
   ```c
   int x = INT_MAX; x = x + 1;
   ```
3. 解释为什么 `unsigned char a = 200, b = 100; int s = a + b;` 得到 `300` 而不是 `44`。

<details>
<summary>参考答案</summary>

1. 本机（小端）输出 `44 33 22 11`。
2. `int` 版本报 `runtime error: signed integer overflow`；`unsigned` 版本正常回绕为 `0`。
3. 因为 `a`、`b` 在相加前被**整型提升**为 `int`（32 位能容纳 300），加法在 `int` 里完成；
   只有把结果再赋回 `unsigned char` 才会截断成 `300 - 256 = 44`。

</details>

## 11. 小结

- x86-64 Linux（LP64）：`int=4`、`long=8`、指针 `=8`。
- 负数用补码，`-1` 是全 1；同一串位按有符号/无符号解释结果不同。
- x86-64 是**小端**：低位字节在低地址。
- 无符号溢出回绕（有定义），有符号溢出是 UB（UBSan 可抓）。
- 窄类型运算会先整型提升为 `int`。
- 下一课 L10：浮点数在内存里怎么存（IEEE-754）。

## 🍎🧩 跨平台差异

- **数据模型**：Linux/macOS 64 位是 LP64（`long=8`）；Windows 64 位是 LLP64（`long=4`，`long long=8`）。
- **字节序**：x86-64 小端；部分 ARM 可配置；网络传输统一用大端。
- **`char` 符号**：x86 Linux 上 `char` 默认 signed；ARM 上常见 unsigned，需显式写 `signed/unsigned char`。
- **`int` 不一定是 4 字节**：标准只保证 `sizeof(char)==1` 且 `short<=int<=long`，定长请用 `<stdint.h>`。
