# L04 · 汇编与目标文件：`.s → .o`（ELF 节区成形）

## 学习目标

- 会用 `gcc -c` 生成目标文件 `.o`，知道它是 **ELF 可重定位文件**。
- 认清 `.text / .rodata / .data / .bss` 各自放什么。
- 用 `objdump -h`、`readelf -S`、`nm -S` 亲手验证变量的归属。
- 理解 **`.bss` 为什么不在文件里占空间**（NOBITS）。
- 认识指针初始值的特殊节 `.data.rel.local`（PIE 下的细节）。

## 前置知识

- L01–L03：四阶段、预处理、编译到汇编。
- 知道变量有「全局 / 局部 / static / const」这些区别。

## 1. 概念：汇编器把符号分门别类放进「节」

```mermaid
flowchart LR
    A["sections.s 汇编"] -->|"gcc -c / as"| B["sections.o<br/>ELF 可重定位文件"]
    B --> T[".text：指令"]
    B --> R[".rodata：只读数据"]
    B --> D[".data：已初始化可写数据"]
    B --> Z[".bss：零初始化数据（NOBITS）"]
    B --> S[".symtab / .rela.*：符号表 / 重定位表（L05）"]
```

**目标文件里所有节的地址都是 0**（还没链接，不知道最终放哪），
它只记录「这个节多大、里面有什么、需要链接器补哪些地址」。真正分配地址在 L05 链接阶段。

### 先认识 ELF 文件头的前 16 个字节（`e_ident`）

```mermaid
packet-beta
title ELF64 的 e_ident（前 16 字节，8 位一段）
0-7: "0x7f"
8-15: "E (0x45)"
16-23: "L (0x4c)"
24-31: "F (0x46)"
32-39: "EI_CLASS=2 (64 位)"
40-47: "EI_DATA=1 (小端)"
48-55: "EI_VERSION=1"
56-63: "EI_OSABI=0 (SysV)"
64-127: "EI_ABIVERSION + 7 字节填充"
```

`file sections.o` 的输出正是靠这几个字节判断「ELF64、x86-64、可重定位」的。

## 2. 代码

`sections.c`（完整注释见文件）刻意定义了各种存储类别的变量：

```c
int g_init = 42;          /* .data  已初始化全局 */
int g_zero;               /* .bss   未初始化全局 */
static int s_init = 7;    /* .data  静态全局（本地符号） */
static int s_zero;        /* .bss   静态全局 */
const int g_const = 100;  /* .rodata 只读 */
const char *g_str = "hello"; /* 指针在 .data.rel.local，字面量在 .rodata */

int add(int a, int b) { return a + b; } /* .text */

int main(void)
{
    int local = 5;            /* 栈 */
    static int st_local = 9;  /* .data（不在栈上！） */
    static int st_local_zero; /* .bss  */
    ...
}
```

## 3. 🧠 内存视角：每个变量到底住哪

| 变量 | 节 | 大小 | 文件里有内容吗 | 权限 | 生命周期 |
|---|---|---|---|---|---|
| `add` / `main` | `.text` | — | ✅ | 读+执行 | 程序全程 |
| `g_const` | `.rodata` | 4 | ✅ | 只读 | 程序全程 |
| `"hello"` 字面量 | `.rodata` | 6 | ✅ | 只读 | 程序全程 |
| `g_init` | `.data` | 4 | ✅ | 读写 | 程序全程 |
| `s_init` | `.data` | 4 | ✅ | 读写（本地符号） | 程序全程 |
| `st_local` | `.data` | 4 | ✅ | 读写 | 程序全程（**不是栈！**） |
| `g_zero` | `.bss` | 4 | ❌ 不占文件 | 读写（清零） | 程序全程 |
| `s_zero` | `.bss` | 4 | ❌ | 读写 | 程序全程 |
| `st_local_zero` | `.bss` | 4 | ❌ | 读写 | 程序全程 |
| `g_str`（指针本身） | `.data.rel.local` | 8 | ✅（含重定位） | 读写 | 程序全程 |
| `local` | 栈 | 4 | ❌（运行时才有） | 读写 | 函数调用期间 |

```mermaid
block-beta
  columns 1
  ro[".rodata：有文件内容、只读"]
  da[".data：有文件内容、可写"]
  bss[".bss：无文件内容、加载时清零"]
  note["同一份 ELF：.data 占文件，.bss 只在内存里占"]
  ro --> da --> bss --> note
```

### 为什么 `.bss` 不占文件体积？

`readelf -S` 里 `.bss` 的类型是 **`NOBITS`**：文件里没有它的字节，只记录「需要多大、什么权限」。
加载器负责分配内存并清零。实测 `.bss` 的文件偏移和 `.rodata` 相同（都是 `0x110`），
因为 `.bss` 根本没有占用文件区间：

```text
[ 4] .bss       NOBITS   0000000000000000  00000110
     000000000000000c  ...
[ 5] .rodata    PROGBITS 0000000000000000  00000110
     0000000000000071  ...
```

如果变量写成 `int arr[1000000];`（未初始化），它会进 `.bss`，**文件不会因此增大 4MB**，
但运行时进程会实实在在占 4MB 内存。

### 为什么 `g_str` 在 `.data.rel.local`？

`g_str` 的初值 `"hello"` 的地址要等**链接后**才知道。默认生成 PIE（位置无关）时，
这类「指向别处的指针」会被单独放进可重定位数据节 `.data.rel.local`，
方便链接器写地址、也方便部分只读重定位。用 `-no-pie` 编译时它通常直接落进 `.data`。

## 4. 编译与观察

```bash
cd study/L04_object

make            # sections.o + sections.out
make run        # 运行
make inspect    # file / objdump -h / readelf -S / nm -S / size / ls -l
```

单独命令：

```bash
gcc -std=c11 -g -O0 -c sections.c -o sections.o   # 只编译+汇编，不链接
gcc sections.o -o sections.out                     # 链接
```

## 5. 真实输出（本机实测）

运行：

```text
$ ./sections.out
g_init=42 g_zero=0 s_init=7 s_zero=0
g_const=100 g_str=hello local=5 st=9
add(2,3)=5
```

`objdump -h`（节大小 / 地址 / 文件偏移；节地址全是 0）：

```text
Idx Name          Size      VMA               LMA               File off  Algn
  0 .text         000000c2  0000000000000000  0000000000000000  00000040  2**0
  1 .data         0000000c  0000000000000000  0000000000000000  00000104  2**2
  2 .bss          0000000c  0000000000000000  0000000000000000  00000110  2**2
  3 .rodata       00000071  0000000000000000  0000000000000000  00000110  2**3
  4 .data.rel.local 00000008 ...                             00000188  2**3
```

- `.data` 12 字节 = `g_init(4)+s_init(4)+st_local(4)`
- `.bss` 12 字节 = `g_zero(4)+s_zero(4)+st_local_zero(4)`
- `.rodata` 113 字节 = `g_const(4)+"hello\0"(6)+printf 格式串`
- `.data.rel.local` 8 字节 = 指针 `g_str`

`nm -S`（符号类型：`T` 代码、`D` 已初始化数据、`B` bss、`R` rodata、`U` 未定义；**小写=本地**）：

```text
0000000000000000 0000000000000018 T add
0000000000000000 0000000000000004 R g_const
0000000000000000 0000000000000004 D g_init
0000000000000000 0000000000000008 D g_str
0000000000000000 0000000000000004 B g_zero
0000000000000018 00000000000000aa T main
                 U printf
0000000000000004 0000000000000004 d s_init
0000000000000004 0000000000000004 b s_zero
0000000000000008 0000000000000004 d st_local.1
0000000000000008 0000000000000004 b st_local_zero.0
```

注意：

- `s_init`、`s_zero` 是小写 `d/b`，说明它们是**本地符号**（`static`）。
- `st_local.1`、`st_local_zero.0`：静态局部变量在符号表里带上了编号后缀。
- `printf` 是 `U`（undefined）：**它不在这个 .o 里**，要等链接时去 libc 找（L05）。

可执行文件的 `size`（此时 `.bss` 会被算进 bss，但不占文件）：

```text
   text    data     bss     dec     hex filename
   1709     624      16    2349     92d sections.out
```

文件实际大小：`sections.o` 5792 字节，`sections.out` 17928 字节。

## 6. 常见坑

- **`static` 局部变量不在栈上**：它生命周期是整个程序，住在 `.data/.bss`。
- **`const` 局部变量**通常仍在栈上（只是不可改）；**`const` 全局/`static const`** 才进 `.rodata`。
- **字符串字面量**在 `.rodata`，但它被赋给一个指针变量时，**指针变量自己在数据段**。
- **未初始化全局**进 `.bss` 不是 `.data`；`= 0` 也等价于未初始化，通常仍进 `.bss`。
- **.o 里地址都是 0**：别在目标文件阶段找最终地址。

## 7. 练习（答案在 `answer/`）

1. 增加两个全局数组 `const char A[] = "hi";` 和 `char B[] = "hi";`，
   用 `nm` 看它们分别是什么符号类型，在哪个节。
2. 把 `g_str` 改成 `char g_buf[] = "hello";`，重新看它落在哪个节、为什么不再需要 `.data.rel.local`。
3. 用 `readelf -S` 证明 `.bss` 是 `NOBITS`，并说明如何用文件大小间接验证它不占文件。

<details>
<summary>参考答案</summary>

1. 实测：`A` 是 `R`（`.rodata`，因为 `const` 数组），`B` 是 `D`（`.data`，可写）。
   ```text
   0000000000000000 0000000000000003 R A
   0000000000000000 0000000000000003 D B
   ```

2. `char g_buf[] = "hello";` 是**数组**，内容直接存在数组里，落在 `.data`（可写），
   不再需要一个「指向别处的指针」，所以不需要 `.data.rel.local`。

3. `readelf -S` 中 `.bss` 的 Type 是 `NOBITS`，且它的 `Offset` 与下一个 `.rodata` 相同（都是 `0x110`）。
   说明它不占用文件区间；在 `.data` 之后文件直接就是 `.rodata`，中间没有 `.bss` 的字节。

</details>

## 8. 小结

- 汇编产物是 ELF **可重定位文件**，节地址全为 0。
- 代码 `.text`、只读 `.rodata`、已初始化数据 `.data`、零初始化数据 `.bss`。
- `.bss` 是 `NOBITS`，**不占文件体积**，加载时清零。
- `static` 改变符号可见性和局部变量生命周期；`const` 全局才进 `.rodata`。
- `nm` 的 `T/D/B/R/U` 与大小写能读出符号类型和链接属性。
- 下一课 L05：把 `.o` 链接起来，解决 `printf` 这种 `U` 符号，并看**重定位**。

## 🍎🧩 跨平台差异

- **macOS（Mach-O）**：没有 `.bss` 这个名字，用 `__DATA,__bss`；`readelf` 换成 `otool -l/-s`；`nm` 仍可用但符号带 `_` 前缀。
- **Windows PE**：节名类似 `.text/.data/.rdata/.bss`，用 `objdump -h` 或 `dumpbin /headers`。
- **ARM64**：节的结构与 ELF 标准一致，`readelf` 通用；`.text` 里是指令编码不同。
- `NOBITS`、`.rodata`、`.data`、`.bss` 的语义是 ELF 通用概念，跨 Linux/ARM 一致。
