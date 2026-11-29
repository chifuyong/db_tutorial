# L11 · 字符与字符串：ASCII / UTF-8 / NUL 的字节真相

## 学习目标

- 理解 `char` 就是 1 字节整数，`'A'` 就是 `65`。
- 区分 **字符数组 `char s[]`** 与 **字符指针 `char *p`** 的内存布局。
- 认清 C 字符串的结尾一定有一个 `'\0'`（0 号字节）。
- 看懂 UTF-8：一个汉字通常占 3 字节。
- 明白 `char` 的符号性是**实现定义**的。

## 前置知识

- L09：整数、补码、字节序。
- L04：`.rodata` 与栈。

## 1. 字符就是小整数

```text
'A' = 65 (0x41)
'0' = 48, ' ' = 32, '\n' = 10
```

ASCII 把常用字符映射到 `0..127`。`char` 在内存里就存这个整数（1 字节）。
`'A'` 和 `65` 在 C 里几乎是同一回事（`'A'` 的类型是 `int`，值是 65）。

## 2. 字符串 = 字节序列 + `'\0'`

`"hello"` 在内存里是 6 个字节：

```mermaid
block-beta
  columns 6
  b0["+0<br/>'h' 68"]
  b1["+1<br/>'e' 65"]
  b2["+2<br/>'l' 6c"]
  b3["+3<br/>'l' 6c"]
  b4["+4<br/>'o' 6f"]
  b5["+5<br/>'\\0' 00"]
```

实测：

```text
s 的内存     : 68 65 6c 6c 6f 00
```

`strlen` 数到第一个 `'\0'` 为止，所以 `strlen("hello") == 5`；
而 `sizeof("hello") == 6`（包含结尾的 `'\0'`）。

## 3. 数组 vs 指针：最容易被搞混的地方

```mermaid
flowchart LR
    subgraph STACK["栈（当前函数）"]
      ARR["char s[6]<br/>h e l l o \\0<br/>内容可改"]
      PTR["char *p（8 字节）<br/>存的是一个地址"]
    end
    PTR -->|"指向"| RO["&#46;rodata<br/>h e l l o \\0<br/>只读！"]
```

| 写法 | 变量本身 | 内容在哪 | 可修改吗 | `sizeof` |
|---|---|---|---|---|
| `char s[] = "hello";` | 数组，6 字节在栈 | 数组自己的存储 | ✅ 可以 | 6 |
| `char *p = "hello";` | 指针，8 字节在栈 | `.rodata` 字面量 | ❌ 修改是 UB | 8 |

实测：

```text
sizeof(s) = 6  strlen(s) = 5
sizeof(p) = 8  strlen(p) = 5
```

## 4. UTF-8：中文是多字节

`"内存"` 的 UTF-8 编码：

```text
zh 的内存    : e5 86 85 e5 ad 98 00
```

- `内` = `U+5185` → `e5 86 85`（3 字节）
- `存` = `U+5B58` → `e5 ad 98`（3 字节）
- 末尾 `00` 是 `'\0'`

所以 `sizeof("内存") = 7`，`strlen("内存") = 6`。

## 5. 🧠 内存视角

| 对象 | 区域 | 大小 | 生命周期 |
|---|---|---|---|
| `char c` | 栈（或数据段） | 1 | 随作用域 |
| `char s[6] = "hello"` | 栈（局部） | 6 | 函数调用期间 |
| `char *p` | 栈（局部） | 8（指针） | 函数调用期间 |
| `"hello"` 字面量 | `.rodata` | 6 | 程序全程、只读 |
| `char buf[16]` | 栈 | 16 | 函数调用期间，其余字节补 0 |

`objdump -s -j .rodata strings.out` 能直接看到 `hello` 和中文的 UTF-8 字节。

## 6. 编译与观察

```bash
cd study/L11_chars
make            # strings.out
make run        # 打印字符、字节、sizeof/strlen
make inspect    # 运行 + 查看 .rodata
```

## 7. 真实输出（本机实测）

```text
'A' = 65 (0x41)
'0' = 48, ' ' = 32, '\n' = 10

sizeof(s) = 6  strlen(s) = 5
sizeof(p) = 8  strlen(p) = 5
s 的内存     : 68 65 6c 6c 6f 00

sizeof("内存") = 7  strlen("内存") = 6
zh 的内存    : e5 86 85 e5 ad 98 00

unsigned char 0x80 = 128
signed   char 0x80 = -128
(char)200 = -56

sizeof(buf) = 16  strlen(buf) = 3
buf             : 61 62 63 00 00 00 00 00 00 00 00 00 00 00 00 00

strcmp("abc", "abd") = -1
```

## 8. 常见坑

- **对指针用 `sizeof`**：`sizeof(p)` 是指针大小（8），不是字符串长度。
- **修改字符串字面量**：`char *p = "hi"; p[0] = 'H';` 是 UB，本机直接**段错误**。
  要改就写 `char s[] = "hi"; s[0] = 'H';`。
- **`char` 符号性**：`(char)200` 在某些平台是 `-56`，某些是 `200`；需要明确时用 `signed/unsigned char`。
- **`strlen` 不含 `'\0'`**：分配缓冲区要 `strlen(src) + 1`。
- **缓冲区溢出**：`strcpy/strcat/gets` 不检查长度，用 `strncpy/snprintf/fgets`。
- **中文按字节处理**：`char` 遍历会把一个汉字拆成 3 个字节，别按“字符数”算长度。

## 9. 练习（答案在 `answer/`）

1. 打印 `sizeof("hello")` 与 `strlen("hello")`，解释为什么差 1。
2. 分别尝试修改 `char *p = "hello"` 和 `char s[] = "hello"` 的第一个字符，观察结果。
3. 打印 `"你好"` 的每个字节（含 `'\0'`），说明它一共占几个字节。

<details>
<summary>参考答案</summary>

1. `sizeof` 包含结尾 `'\0'`，所以是 6；`strlen` 数到 `'\0'` 之前，所以是 5。
2. 改 `p[0]`：运行时**段错误**（字面量在只读的 `.rodata`）；改 `s[0]`：成功，因为数组在可写内存。
3. `e4 bd a0 e5 a5 bd 00`（`你`=3 字节，`好`=3 字节，NUL=1），共 7 字节。

</details>

## 10. 小结

- `char` 是 1 字节整数；`'A' == 65`。
- C 字符串以 `'\0'` 结尾；`sizeof` 含 NUL，`strlen` 不含。
- `char[]` 内容可改，`char *` 指向的 `.rodata` 字面量不可改。
- 中文 UTF-8 一般 3 字节/字；按字节处理要小心。
- 下一课 L12：类型转换（提升、截断、符号扩展）与对齐初探。

## 🍎🧩 跨平台差异

- **源码/终端编码**：源文件通常是 UTF-8；Windows 控制台默认代码页可能不同，中文可能乱码。
- **`char` 符号性**：x86 Linux 默认 signed，ARM 常见 unsigned；涉及 >127 的字节时务必写 `unsigned char`。
- **宽字符**：Windows `wchar_t` 是 2 字节（UTF-16），Linux 是 4 字节（UTF-32）；跨平台建议统一用 UTF-8 + `char`。
- ASCII 在几乎所有平台一致（`'A'==65`）。
