# L06 · 动态链接：`.so`、`PLT/GOT`、加载时重定位

## 学习目标

- 会编译共享库（`-fPIC -shared`）并链接使用（`-lxxx` + `rpath`）。
- 理解可执行文件里为什么只记「`NEEDED: libgreet.so`」，而不拷贝库代码。
- 看懂 **`PLT`（跳板）→ `GOT`（地址表）→ 真实函数** 的调用链。
- 知道 `RUNPATH` / `LD_LIBRARY_PATH` 如何影响「库找不到」。
- 认识 `BIND_NOW`（立即绑定）与惰性绑定的区别。

## 前置知识

- L05：符号解析、重定位、`U/T` 符号。
- 知道「静态库把代码拷进可执行文件，动态库不拷」。

## 1. 概念：静态链接 vs 动态链接

```mermaid
flowchart LR
    subgraph S["静态链接（L05）"]
      A1["app.out"] --- A2["math_utils.o 的代码<br/>被复制进来"]
    end
    subgraph D["动态链接（本课）"]
      B1["use_greet.out"] -. "NEEDED: libgreet.so" .-> B2["libgreet.so<br/>运行时才映射"]
    end
```

- **静态库 `.a`**：链接时把用到的 `.o` **复制**进可执行文件（体积变大，部署简单）。
- **动态库 `.so`**：可执行文件只留一个「依赖记录」，运行时由**动态链接器**把 `.so` 映射进来，
  多个进程共享同一份库代码（体积小、可独立升级库）。

## 2. 代码

- `greet.h`：声明 `void greet(const char *);`
- `libgreet.c`：实现 `greet`（会调用 `printf`），编译成 `libgreet.so`。
- `use_greet.c`：调用 `greet`，编译成 `use_greet.out`。

```c
/* libgreet.c */
void greet(const char *name) { printf("Hello, %s!\n", name); }

/* use_greet.c */
int main(void) { greet("dynamic linking"); return 0; }
```

## 3. 🧠 内存视角：运行时到底映射了什么

程序启动时，动态链接器（`ld-linux-x86-64.so.2`）按 `NEEDED` 把库映射进进程地址空间：

```mermaid
block-beta
  columns 1
  hi["高地址：栈"]
  libc["libc.so.6（mmap 映射）"]
  libg["libgreet.so（mmap 映射，含 greet 的代码）"]
  got["use_greet.out 的 .got.plt（可写，存真实地址）"]
  plt["use_greet.out 的 .plt/.plt.sec（可执行，跳板）"]
  text["use_greet.out 的 .text（main 等）"]
  lo["低地址 0x1000"]
  hi --> libc --> libg --> got --> plt --> text --> lo
```

- `greet` 的**机器码只存在于 `libgreet.so`**，可执行文件里没有它的实现。
- 可执行文件里只有 `greet@plt` 这个**小跳板**，以及一个存放真实地址的 **GOT 表项**。
- GOT（Global Offset Table）位于**可写**数据段（本程序在 `0x3fd0` 一带）。

### ELF64 动态段表项（`Elf64_Dyn`，16 字节）

`readelf -d` 读的就是这张表：

```mermaid
packet-beta
title ELF64 Elf64_Dyn（16 字节）
0-63: "d_tag：条目类型（如 NEEDED=1、RUNPATH=29、FLAGS=30）"
64-127: "d_val / d_ptr：值或指针（如库名在字符串表的下标）"
```

本程序的关键条目：

```text
(NEEDED)  Shared library: [libgreet.so]
(NEEDED)  Shared library: [libc.so.6]
(RUNPATH) Library runpath: [$ORIGIN]
(FLAGS)   BIND_NOW
```

## 4. 编译与观察

```bash
cd study/L06_dynamic

make            # 生成 libgreet.so 和 use_greet.out
make run        # 运行（能直接跑，因为链接时写了 rpath=$ORIGIN）
make missing    # 反例：不写 rpath 的可执行文件，运行会找不到库
make inspect    # ldd / readelf -d / nm -D / readelf -r / objdump -d
```

手工步骤：

```bash
gcc -std=c11 -g -O0 -fPIC -shared libgreet.c -o libgreet.so
gcc -std=c11 -g -O0 -c use_greet.c -o use_greet.o
gcc use_greet.o -L. -lgreet -Wl,-rpath,'$ORIGIN' -o use_greet.out
```

- `-fPIC`：生成位置无关代码，库才能被映射到任意地址。
- `-shared`：产出共享库。
- `-Wl,-rpath,'$ORIGIN'`：把「去可执行文件所在目录找库」写进程序（`$ORIGIN` 要防 make 展开，写成 `$$ORIGIN`）。

## 5. 真实输出（本机实测）

运行：

```text
$ ./use_greet.out
Hello, dynamic linking!
```

没有 rpath 的版本（`make missing`）：

```text
$ ./use_greet_norpath.out
./use_greet_norpath.out: error while loading shared libraries:
libgreet.so: cannot open shared object file: No such file or directory
```

`ldd`（库被解析到进程地址空间的高地址）：

```text
	linux-vdso.so.1 (...)
	libgreet.so => .../L06_dynamic/./libgreet.so (0x0000783bb9871000)
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (0x0000783bb9600000)
	/lib64/ld-linux-x86-64.so.2 (...)
```

`nm -D libgreet.so`（动态符号表）：`greet` 是 `T`（已定义），`printf` 是 `U`：

```text
0000000000001119 T greet
                 U printf@GLIBC_2.2.5
```

`readelf -r use_greet.out` 的 `.rela.plt`（GOT 里要填的地址）：

```text
Relocation section '.rela.plt' ... contains 1 entry:
  Offset          Info           Type            Sym. Name + Addend
000000003fd0  000300000007 R_X86_64_JUMP_SLO  greet + 0
```

> `readelf` 因列宽把 `R_X86_64_JUMP_SLOT` 截断显示成 `JUMP_SLO`，实际类型是 `JUMP_SLOT`。
> `0x3fd0` 就是 `greet` 的 GOT 表项地址。

`objdump -d` 里的关键两段：

```asm
0000000000001050 <greet@plt>:
    1050: endbr64
    1054: jmp    *0x2f76(%rip)        # 3fd0 <greet@Base>   <- 跳到 GOT[greet]

0000000000001149 <main>:
    ...
    115b: call   1050 <greet@plt>     <- main 调用的是 PLT 跳板，不是 libgreet 里的函数
```

`nm use_greet.out` 里 `greet` 仍然是 `U`——它的实现根本不在这个文件里。

## 6. PLT / GOT 调用链

```mermaid
flowchart LR
    M["main: call greet@plt"] --> P["PLT 跳板<br/>jmp *GOT[greet]"]
    P --> G["GOT[greet] = 0x3fd0"]
    G -->|"绑定后存入真实地址"| R["libgreet.so 中的 greet"]
    L["动态链接器 ld.so"] -.->|"填 GOT"| G
```

- **PLT**（Procedure Linkage Table，在可执行段）：每个外部函数一个小跳板。
- **GOT**（Global Offset Table，在可写数据段）：存放外部函数/数据的真实地址。
- 传统做法是**惰性绑定**：第一次调用时才由 `ld.so` 解析并回填 GOT。
- **但本程序是 `BIND_NOW`**（见上面 `FLAGS BIND_NOW`，Ubuntu 默认的加固/FULL RELRO）：
  所有地址在**程序启动时**就一次性填好，之后 GOT 甚至可以变只读。

## 7. 常见坑

1. **库找不到**：要么链接时写 `-Wl,-rpath,...`，要么运行时 `LD_LIBRARY_PATH=.`，要么装到系统库目录。
2. **`$ORIGIN` 被 make 吃掉**：Makefile 里必须写 `$$ORIGIN`。
3. **改了库要重新生成 `.so`**：只要函数签名/ABI 不变，**不需要重新链接**使用它的程序（下面练习会验证）。
4. **`-fPIC` 不能省**：共享库必须是位置无关的；在某些平台/写法下省掉会直接报重定位错误。
5. **静态库与动态库同名**：`-lfoo` 优先找 `libfoo.so`，再找 `libfoo.a`；要强制静态用 `-Wl,-Bstatic` 或直接给 `.a`。

## 8. 练习（答案在 `answer/`）

1. 用 `LD_LIBRARY_PATH=. ./use_greet_norpath.out` 运行，验证能否成功；比较它和 `rpath` 的区别。
2. 把 `libgreet.c` 里的 `Hello,` 改成 `Hi,`，**只重新生成 `libgreet.so`**、不重新链接 `use_greet.out`，再运行，观察输出并解释。
3. 在 `use_greet.out` 里用 `nm` 找 `greet`，为什么看不到它的定义？

<details>
<summary>参考答案</summary>

1. 能成功（本机实测输出 `Hello, dynamic linking!`）。`LD_LIBRARY_PATH` 是**运行时**的环境变量，
   优先级高但不写进文件；`rpath/RUNPATH` 是**链接时写进 ELF** 的搜索路径，部署后无需设置环境变量。
2. 输出变成 `Hi, dynamic linking!`。因为 `greet` 的机器码在 `libgreet.so` 里，`use_greet.out`
   每次运行都会加载最新的 `.so`，只要 ABI 不变无需重新链接。
3. `nm use_greet.out` 显示 `U greet`。可执行文件里只有 `greet@plt` 跳板和 GOT 表项，
   `greet` 的实现不在其中，靠动态链接器在运行时解析。

</details>

## 9. 小结

- 动态库用 `-fPIC -shared` 生成；可执行文件只记录 `NEEDED`，不拷贝库代码。
- 调用外部函数走 **`PLT → GOT → 真实地址`**。
- `RUNPATH`（`rpath`）把库搜索路径写进 ELF；`LD_LIBRARY_PATH` 是运行时环境变量。
- 本环境默认 `BIND_NOW`：启动时一次性绑定（非惰性）。
- 下一课 L07：多文件工程中 `static/extern` 对**符号可见性**的影响。

## 🍎🧩 跨平台差异

- **macOS**：动态库是 `.dylib`，用 `-dynamiclib -install_name @rpath/...`；`ldd` 换成 `otool -L`；`rpath` 用 `@rpath`。
- **Windows**：动态库是 `.dll`，链接用导入库 `.lib`；没有 `rpath`，靠 DLL 搜索顺序或清单文件。
- **ARM64**：同样是 PLT/GOT 机制，但重定位类型与跳板指令不同。
- `BIND_NOW`/RELRO 是发行版加固选项，不同系统默认值不同（macOS 也有类似机制）。
