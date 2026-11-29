# L05 · 链接：`.o → 可执行文件`（符号解析 + 重定位 + 静态库）

## 学习目标

- 理解链接器要解决的两件事：**符号解析**和**重定位**。
- 会用 `nm` 看 `U/T/B/D`，用 `objdump -r` 看重定位项。
- 会打包/使用**静态库** `libxxx.a`，知道 **`-l` 的顺序为什么重要**。
- 理解最终可执行文件里 `printf` 为什么仍是 `U`（留给动态链接，L06）。

## 前置知识

- L04：目标文件的节区和符号。
- 知道「声明 vs 定义」：`extern int x;` 是声明，`int x;` 是定义。

## 1. 概念：链接器做什么

多个 `.o` 各自是「半成品」，里面有：

- **已定义符号**（`T/D/B/R`）：本文件里有实现/存储。
- **未定义符号**（`U`）：只知道名字，不知道在哪。

链接器把多个 `.o` 和库拼起来，做两件事：

```mermaid
flowchart LR
    A["main.o<br/>U: add, mul, math_calls, printf"] --> L{"链接器 ld"}
    B["math_utils.o<br/>T: add, mul / B: math_calls"] --> L
    C["libc（动态）<br/>printf"] --> L
    L -->|"1. 符号解析<br/>把 U 和定义配对"| S["所有符号都有归属"]
    L -->|"2. 重定位<br/>把占位地址改成真实地址"| R["app.out 可执行文件"]
```

- **符号解析**：`main.o` 说「我要 `add`」，链接器在别的 `.o`/库里找到 `add` 的定义。
- **重定位**：`main.o` 里 `call add` 的位置现在填的是「占位」，链接器把它改成 `add` 的**最终地址**（或 PLT 跳板）。

## 2. 代码

- `math_utils.h`：**声明** `add/mul` 和 `extern int math_calls;`。
- `math_utils.c`：**定义**这三个东西（`math_calls` 初值 0 → 进 `.bss`）。
- `main.c`：调用它们，并调用 `printf`。

```c
/* math_utils.h 里只有声明，不分配存储 */
int add(int a, int b);
extern int math_calls;

/* math_utils.c 里才是定义 */
int math_calls = 0;                 /* .bss，符号 B */
int add(int a, int b) { ... }       /* .text，符号 T */
```

## 3. 🧠 内存视角：链接前 vs 链接后

| 阶段 | 节地址 | 符号 | `math_calls` 在哪 |
|---|---|---|---|
| `main.o` / `math_utils.o` | 全是 `0` | `main.o` 里 `add/mul/math_calls` 是 `U` | 还不确定 |
| 链接后 `app.out` | 分配到虚拟地址（如 `0x4014`） | `add/mul` 变 `T`，`math_calls` 变 `B` | `.bss`，地址固定 |

- 链接**决定了各节的最终虚拟地址**，所以 `.data/.bss` 里的变量终于有了稳定地址。
- 但 `printf` 仍然 `U`：它来自**动态库 libc**，地址要等程序**加载时**由动态链接器填（L06）。

### 重定位项长什么样（ELF64 的 `Rela`，24 字节）

```mermaid
packet-beta
title ELF64 Rela 重定位项（24 字节）
0-63: "r_offset：要填地址的位置（8 字节）"
64-95: "r_info 低 32 位：符号表下标"
96-127: "r_info 高 32 位：重定位类型（如 PLT32=4）"
128-191: "r_addend：加数（8 字节）"
```

两类常见类型：

- `R_X86_64_PLT32`：用于**函数调用**，指向 PLT 跳板（L06 详解）。
- `R_X86_64_PC32`：用于**数据引用**（如 `math_calls`、`.rodata`），按「相对当前指令的偏移」计算。

## 4. 编译与观察

```bash
cd study/L05_link

make            # app.out（直接链接两个 .o）+ app_lib.out（链接静态库）
make run        # 运行两个可执行文件
make broken     # 故意漏掉 math_utils.o，看“未定义引用”错误
make inspect    # nm / objdump -r / ar t / ldd
```

手工步骤：

```bash
gcc -c main.c -o main.o
gcc -c math_utils.c -o math_utils.o
gcc main.o math_utils.o -o app.out               # 方式一：直接链接

ar rcs libmathutils.a math_utils.o               # 打包静态库
gcc main.o -L. -lmathutils -o app_lib.out        # 方式二：链接静态库
```

## 5. 真实输出（本机实测）

运行（两种链接方式结果一致）：

```text
x=5 y=20 calls=2
```

### `main.o` 的符号（引用方，都是 `U`）

```text
                 U add
0000000000000000 T main
                 U math_calls
                 U mul
                 U printf
```

### `math_utils.o` 的符号（定义方）

```text
0000000000000000 T add
0000000000000000 B math_calls     # 初值 0 -> .bss -> B
0000000000000027 T mul
```

### `main.o` 的重定位项（只看 `.text`）

```text
RELOCATION RECORDS FOR [.text]:
OFFSET           TYPE              VALUE
0000000000000017 R_X86_64_PLT32    add-0x0000000000000004
0000000000000029 R_X86_64_PLT32    mul-0x0000000000000004
0000000000000032 R_X86_64_PC32     math_calls-0x0000000000000004
0000000000000041 R_X86_64_PC32     .rodata-0x0000000000000004
000000000000004e R_X86_64_PLT32    printf-0x0000000000000004
```

这几行就是「占位待填」：`call add`、`call mul`、访问 `math_calls`、取格式串地址、调 `printf`。
链接器会把这些位置逐一改写。

### 漏掉 `math_utils.o` 时的链接错误（`make broken`）

```text
/usr/bin/ld: main.o: in function `main':
main.c:20:(.text+0x17): undefined reference to `add'
main.c:21:(.text+0x29): undefined reference to `mul'
main.c:24:(.text+0x32): undefined reference to `math_calls'
collect2: error: ld returned 1 exit status
```

### 静态库成员

```text
$ ar t libmathutils.a
math_utils.o
```

静态库本质就是「一堆 `.o` 的归档」。链接器**只把真正被用到的成员**拉进可执行文件。

### 链接后的可执行文件（节选）

```text
0000000000001149 T main
00000000000011a2 T add
00000000000011c9 T mul
0000000000004014 B math_calls
                 U printf@GLIBC_2.2.5
```

`add/mul/math_calls` 都从 `U` 变成了有地址的 `T/B`；`printf` 仍是 `U`，但带上了
`@GLIBC_2.2.5` 版本标记——它由动态链接器在加载时解决。

### `ldd`

```text
	linux-vdso.so.1 (...)
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (...)
	/lib64/ld-linux-x86-64.so.2 (...)
```

## 6. 常见坑

1. **`-l` 顺序**：引用方（`main.o`）必须写在库**前面**。
   `gcc -L. -lmathutils main.o` 会失败，因为链接器从左到右扫描，先扫库时还没有 `U` 需求，没拉成员。
2. **`libmathutils.a` 对应 `-lmathutils`**：去掉 `lib` 前缀和 `.a` 后缀。
3. **重复定义**：两个 `.o` 都定义 `int math_calls;` → `multiple definition of 'math_calls'`。
4. **`extern` 只是声明**：只写 `extern int x;` 不分配存储；必须有**且仅有一个** `.c` 里定义它。
5. **静态库 vs 直接给 .o**：直接给 `.o` 会全量链接；`.a` 只取用到的成员。

## 7. 练习（答案在 `answer/`）

1. 把 `int math_calls = 0;` 改成 `int math_calls = 1;`，用 `nm` 看它从 `B` 变成什么？运行输出 `calls` 变成几？
2. 故意把命令写成 `gcc -L. -lmathutils main.o -o wrong.out`，观察报错并解释原因。
3. 再写一个 `dup.c` 定义 `int math_calls = 0;`，和 `math_utils.o` 一起链接，贴出错误。

<details>
<summary>参考答案</summary>

1. 非零初值 → 进 `.data`，符号从 `B` 变 `D`；因为初值是 1，两次调用后 `calls=3`。
   ```text
   0000000000000000 T add
   0000000000000000 D math_calls
   0000000000000027 T mul
   ```

2. 报 `undefined reference to 'add'/'mul'/'math_calls'`。因为链接器按从左到右处理，
   先看到 `-lmathutils` 时 `main.o` 还没提出需求，库成员不会被拉入；轮到 `main.o` 时已经晚了。

3. `multiple definition of 'math_calls'`：
   ```text
   /usr/bin/ld: dup.o:(.bss+0x0): multiple definition of `math_calls';
   math_utils.o:...: first defined here
   ```

</details>

## 8. 小结

- 链接 = **符号解析**（U 找定义）+ **重定位**（填真实地址）。
- `nm` 的 `U` 表示未定义，`T/B/D/R` 表示已定义；大小写表示全局/本地。
- 静态库 `.a` 是 `.o` 的归档，只拉取用到的成员；`-l` 要放在引用方之后。
- 链接后 `.text/.data/.bss` 才获得最终虚拟地址。
- 动态库符号（如 `printf`）在可执行文件里仍是 `U`，交给加载器（L06）。
- 下一课 L06：动态链接、`.so`、`PLT/GOT`。

## 🍎🧩 跨平台差异

- **macOS**：静态库是 `.a`（`libtool -static` 或 `ar`），动态库是 `.dylib`；`ldd` 换成 `otool -L`。
- **Windows**：静态库 `.lib`，动态库 `.dll` + 导入库 `.lib`；`ar` 换成 `lib.exe`。
- **ARM64**：重定位类型名不同（如 `R_AARCH64_CALL26`、`R_AARCH64_ADR_PREL_PG_HI21`），但「符号解析 + 重定位」机制一致。
- 链接顺序规则（引用方在前）在 GNU ld 上成立；不同链接器细节可能不同，但原则通用。
