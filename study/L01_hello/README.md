# L01 · 环境与第一个程序：gcc 四阶段总览

## 学习目标

- 跑通第一个 C 程序，会用 `gcc` 编译、运行、看退出码。
- 建立「**源码 → 可执行文件**」的全局地图：预处理、编译、汇编、链接。
- 第一次用 `file / size / readelf / objdump` 观察可执行文件。
- 理解：**代码在 `.text`，字符串字面量在 `.rodata`**，`main` 也有自己的栈帧。

## 前置知识

- 会在终端里 `cd / ls / cat`。
- 知道「编译型语言要先编译成机器码再运行」这件事即可。

## 1. 概念：gcc 的四个阶段

一个 `.c` 文件并不是一步变成可执行程序的，而是四步：

```mermaid
flowchart LR
    A["hello.c<br/>源文件"] -->|"gcc -E<br/>预处理"| B["hello.i<br/>展开后的 C 代码"]
    B -->|"gcc -S<br/>编译"| C["hello.s<br/>汇编代码"]
    C -->|"gcc -c<br/>汇编"| D["hello.o<br/>目标文件(ELF)"]
    D -->|"gcc / ld<br/>链接"| E["a.out<br/>可执行文件(ELF)"]
```

- **预处理**：处理 `#include`、`#define`、条件编译，只做**文本替换**，不涉及内存。
- **编译**：把 C 语句翻译成**汇编**（特定 CPU 的指令）。
- **汇编**：把汇编翻译成**机器码**，打包成**目标文件** `.o`（还不能直接运行，缺少外部符号）。
- **链接**：把多个 `.o` 和库拼起来，解决「`printf` 在哪」这类符号问题，得到可执行文件。

> 后面 L02–L05 会把这四步逐一拆开，用工具看清每一步产物。本课先跑通全流程。

## 2. 代码

文件：`hello.c`（完整注释见文件本身）

```c
#include <stdio.h>

int main(void)
{
    printf("Hello, C!\n");  /* 字符串字面量 → 只读数据段 .rodata */
    return 0;               /* 返回值 = 进程退出码 */
}
```

## 3. 🧠 内存视角（本课第一个概念）

程序运行起来后，进程地址空间大致分成这样（细节见 L08）：

```mermaid
block-beta
  columns 1
  hi["高地址 0x7fff..."]
  stack["栈 stack：局部变量、函数返回地址（向低地址长）"]
  heap["堆 heap：malloc 动态分配（向高地址长）"]
  bss[".bss：未初始化的全局/静态变量"]
  data[".data：已初始化的全局/静态变量"]
  rodata[".rodata：字符串字面量、只读常量"]
  text[".text：机器指令（代码）"]
  lo["低地址 0x400000 / 0x1000"]
  hi --> stack --> heap --> bss --> data --> rodata --> text --> lo
```

对 `hello.c` 而言：

| 东西 | 存储区 | 说明 |
|---|---|---|
| `main` 的机器指令 | `.text` | 可执行、只读 |
| `"Hello, C!\n"` | `.rodata` | 只读；整个程序生命周期都在 |
| `main` 的栈帧 | 栈 | 保存返回地址、保存的 `rbp`；本课没有局部变量 |
| 堆 | 未使用 | 没有 `malloc` |

实测字符串确实在 `.rodata`（`0x2000` 是节的地址）：

```text
$ objdump -s -j .rodata hello.out

hello.out:     file format elf64-x86-64

Contents of section .rodata:
 2000 01000200 48656c6c 6f2c2043 2100      ....Hello, C!.
```

`48 65 6c 6c 6f` 就是 ASCII 的 `Hello`，`00` 是字符串结尾的 `\0`。

## 4. 编译与观察

```bash
cd study/L01_hello

make                 # 生成 hello.out
make run             # 运行并打印退出码
make temps           # 生成四阶段中间文件 hello.i / hello.s / hello.o
make inspect         # file + size + readelf -h
```

四阶段手工命令（`make temps` 做的就是这些）：

```bash
gcc -E hello.c -o hello.i     # 预处理
gcc -S hello.i -o hello.s     # 编译 -> 汇编
gcc -c hello.s -o hello.o     # 汇编 -> 目标文件
gcc hello.o    -o hello.temps.out  # 链接 -> 可执行文件
```

## 5. 真实运行输出（本机实测）

```text
$ ./hello.out
Hello, C!
$ echo $?
0
```

四个阶段产物的体积（能直观看到 `.i` 最大，因为头文件被整个粘贴进来了）：

```text
hello.c    2056 bytes
hello.i   15001 bytes   # 预处理后，stdio.h 内容被展开
hello.s    3545 bytes   # 汇编
hello.o    3576 bytes   # 目标文件（含调试信息 -g）
hello.out  17072 bytes  # 链接后可执行文件
```

`file`：

```text
hello.out: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV),
dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, ...
for GNU/Linux 3.2.0, with debug_info, not stripped
```

`size`（text/data/bss 三个关键段的大小，单位字节）：

```text
   text    data     bss     dec     hex filename
   1372     600       8    1980     7bc hello.out
```

`readelf -h`（ELF 头，注意入口点和类型）：

```text
ELF Header:
  Class:                             ELF64
  Data:                              2's complement, little endian
  Type:                              DYN (Position-Independent Executable file)
  Machine:                           Advanced Micro Devices X86-64
  Entry point address:               0x1060
  Number of program headers:         13
  Number of section headers:         37
```

## 6. 一个有意思的细节：`printf` 变成了 `puts`

看 `hello.s` 里 `main` 的核心：

```asm
main:
	endbr64
	pushq	%rbp
	movq	%rsp, %rbp
	leaq	.LC0(%rip), %rax    # .LC0 指向 "Hello, C!"
	movq	%rax, %rdi          # 第 1 个参数（x86-64 用 rdi 传参）
	call	puts@PLT            # 编译器把 printf("...\n") 优化成了 puts
	movl	$0, %eax
	popq	%rbp
	ret
```

GCC 发现 `printf` 只打印一个以 `\n` 结尾的固定字符串，就自动换成了更简单的 `puts`。
这说明：**你写的 C 代码和最终机器指令不是一一对应的**，中间有编译器优化。

## 7. 常见坑

- **只写 `gcc hello.c`**：会默认生成 `a.out`，不是 `hello.out`，别找不到文件。
- **`-o` 位置**：`gcc -o hello.out hello.c` 与 `gcc hello.c -o hello.out` 等价，但输出名参数要跟对。
- **退出码**：`main` 返回 `0` 表示成功；用 `echo $?` 看，不要用 `cat`。
- **`file` 显示 `PIE`**：现代 GCC 默认生成位置无关可执行文件；L08 会解释它对地址的影响。

## 8. 练习（答案在 `answer/`）

1. 把输出改成 `Hello, 内存!`，编译运行，并用 `objdump -s -j .rodata` 找到这段中文的 UTF-8 字节。
2. 让 `main` 返回 `7`，运行后用 `echo $?` 确认退出码是 7。
3. 用 `make temps` 生成 `hello.i`，在其中找到 `printf` 的声明来自哪个头文件。

<details>
<summary>参考答案</summary>

1. 见 `answer/ex1.c`；实测 `.rodata` 中 `内存` 的 UTF-8 是 `e5 86 85 e5 ad 98`：

```text
 2000 01000200 48656c6c 6f2c20e5 8685e5ad  ....Hello, .....
 2010 982100                               .!.
```

2. `return 7;` 后 `./ex1.out; echo $?` 得到 `7`。

3. `hello.i` 里能看到 `extern int printf (const char *__restrict __format, ...);`
   来自 `/usr/include/stdio.h`（预处理把整份头文件粘贴了进来）。

</details>

## 9. 小结

- C 程序要经过 **预处理 → 编译 → 汇编 → 链接** 四步。
- 可执行文件是 ELF；里面有 `.text`（代码）、`.rodata`（只读常量）等节。
- 字符串字面量进 `.rodata`，函数代码进 `.text`，`main` 运行时有栈帧。
- 下一课 L02 专门拆**预处理**。

## 🍎🧩 跨平台差异

- **macOS**：编译器其实是 `clang`；可执行文件是 Mach-O（`otool -h/-l` 替代 `readelf`），`gcc` 命令通常也可用但底层是 clang。字符串常量段叫 `__TEXT,__cstring`。
- **Windows（MinGW/Cygwin）**：可执行文件是 PE（`.exe`），节名不同（如 `.rdata`），`readelf` 换成 `objdump -h` 或 `dumpbin`。
- **ARM64**：`readelf` 仍可用，但 `Machine` 显示 `AArch64`，汇编与寄存器（`x0`–`x30`、`sp`）与 x86-64 不同。本课结论（四阶段、字符串在只读段）跨平台通用。
