# L22 · 结构体内存布局：对齐与 padding

## 学习目标

- 理解结构体成员之间为什么会插入 **padding**。
- 会用 `offsetof` 查偏移、`_Alignof` 查对齐、`sizeof` 看总大小。
- 知道**调整成员顺序**可以减少 padding。
- 了解 `__attribute__((packed))` / `#pragma pack` 的用途与风险。

## 前置知识

- L12 对齐初探；L18 指针。

## 1. 对齐规则（x86-64 简化版）

1. 每个成员放在「它自身对齐值」的整数倍偏移处；
2. 结构体总大小补齐到「最大成员对齐值」的整数倍；
3. `offsetof(struct, member)` 得到成员偏移。

基本对齐：`char=1`、`int=4`、`double=8`。

## 2. 同一个结构体，顺序不同大小不同

```c
struct Bad  { char a; int b; char c; };   /* sizeof = 12 */
struct Good { int b; char a; char c; };   /* sizeof = 8  */
```

### `struct Bad` 的 12 字节

```mermaid
packet-beta
title struct Bad（96 位 = 12 字节）
0-7: "a (1)"
8-31: "padding (3)"
32-63: "b (4)"
64-71: "c (1)"
72-95: "padding (3)"
```

实测：

```text
sizeof=12  align=4
offsetof a=0 b=4 c=8
Bad 的字节     : 11 00 00 00 55 44 33 22 66 00 00 00
```

`b` 需要 4 字节对齐，所以 `a` 后面补了 3 个 `00`；末尾又补 3 个，使总大小是 4 的倍数。
`0x22334455` 以小端存放成 `55 44 33 22`。

### `struct Good` 的 8 字节

```mermaid
packet-beta
title struct Good（64 位 = 8 字节）
0-31: "b (4)"
32-39: "a (1)"
40-47: "c (1)"
48-63: "padding (2)"
```

实测：

```text
sizeof=8  align=4
offsetof b=0 a=4 c=5
Good 的字节    : 55 44 33 22 11 66 00 00
```

把 `int` 放前面后，padding 从 6 字节降到 2 字节。

## 3. `double` 的结构体

```text
struct Mixed { char a; double d; char b; };
sizeof=24  align=8
offsetof a=0 d=8 b=16
```

```mermaid
packet-beta
title struct Mixed（192 位 = 24 字节）
0-7: "a (1)"
8-63: "padding (7)"
64-127: "d (8)"
128-135: "b (1)"
136-191: "padding (7)"
```

`double` 需要 8 对齐，所以 `a` 后面补 7 字节。

## 4. packed：取消 padding

```c
struct Packed { char a; int b; char c; } __attribute__((packed));
```

实测：

```text
sizeof=6  align=1
offsetof a=0 b=1 c=5
```

成员紧挨，但 `b` 落在偏移 1，属于**非对齐访问**：某些架构会崩溃或变慢。
packed 常用于解析网络协议/文件格式，但要清楚代价，且它不是标准 C（GCC/Clang 扩展）。

## 5. 🧠 内存视角

| 结构体 | 大小 | 对齐 | padding 字节数 |
|---|---|---|---|
| `Bad` | 12 | 4 | 6（3 + 3） |
| `Good` | 8 | 4 | 2 |
| `Mixed` | 24 | 8 | 14（7 + 7） |
| `Packed` | 6 | 1 | 0 |

padding 里的内容是**不确定的**（取决于之前栈/内存里残留的值），
所以 `memcmp` 比较两个结构体可能因为 padding 不同而误判“不相等”。

## 6. 编译与观察

```bash
cd study/L22_struct_layout
make
make run
```

## 7. 常见坑

- **以为成员紧挨**：`sizeof(struct)` 往往大于成员之和。
- **用 `memcmp` 比较结构体**：padding 是脏的，结果不可靠；逐个字段比较。
- **序列化直接写结构体**：padding 和字节序都会出问题（L29 会讲正确做法）。
- **`#pragma pack` / packed 的可移植性**：非标准，非对齐访问有风险。
- **结构体赋值会连 padding 一起复制**：语义上没问题，但别依赖 padding 值。
- **大结构体按值传参**：会复制整块（含 padding），大对象应传指针/`const` 引用（C 用指针）。

## 8. 练习（答案在 `answer/`）

1. 手算 `struct { char a; double d; int i; }` 的偏移与大小，再用 `offsetof` 验证。
2. 重排上面三个成员，使 `sizeof` 最小。
3. 解释为什么 `memcmp(&s1, &s2, sizeof s1)` 可能得出错误结论。

<details>
<summary>参考答案</summary>

1. `a@0`，padding 1..7，`d@8`，`i@16`，总大小 24（对齐 8）。
2. 顺序改为 `double d; int i; char a;` → `d@0, i@8, a@12`，尾部补到 16 字节。
3. padding 字节没有被初始化/赋值，两个逻辑上相等的结构体 padding 可能不同，`memcmp` 会判不等。

</details>

## 9. 小结

- 对齐导致 padding；`sizeof(struct) >= Σ成员`。
- `offsetof`/`_Alignof` 是观察布局的工具。
- 重排成员（大的在前）能减少 padding。
- packed 可去 padding，但有非对齐访问与可移植性风险。
- 下一课 L23：union、enum、位域。

## 🍎🧩 跨平台差异

- 对齐规则由 ABI 决定：32 位 x86 上 `double` 常对齐 4，x86-64 对齐 8。
- `__attribute__((packed))` 是 GCC/Clang 扩展；MSVC 用 `#pragma pack`。
- 结构体布局不适合直接跨平台/跨语言二进制交换，应用明确的序列化格式。
