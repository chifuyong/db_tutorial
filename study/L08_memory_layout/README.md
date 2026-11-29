# L08 · 程序内存布局总览（本批的收口）

## 学习目标

- 把前 7 课的碎片拼成一张**完整的进程地址空间图**。
- 用程序打印各类对象的地址，并用 `/proc/self/maps` 验证。
- 理解**节（section）↔ 段（segment）↔ 权限（r-xp/rw-p）**的对应。
- 亲手验证：**栈向低地址长、堆向高地址长、`.bss` 不占文件**。
- 认识 PIE / ASLR / 分页，知道为什么地址每次运行会变。

## 前置知识

- L01–L07 全部（尤其 L04 的节区、L07 的 static/extern）。

## 1. 完整地址空间（本机真实地址）

```mermaid
block-beta
  columns 1
  s0["0xffffffffff600000  [vsyscall]（固定，几乎不用）"]
  s1["0x7ffe5c1cf000 ~ 0x7ffe5c1ad000  [stack]  rw-p（向下生长）"]
  s2["0x709250600000 ~ ...  libc.so.6 / ld-linux.so.2  r-xp / r--p / rw-p"]
  s3["0x3c865000 ~ 0x3c886000  [heap]  rw-p（向上生长）"]
  s4["0x404060  .bss  rw-p（零初始化）"]
  s5["0x404048  .data rw-p（已初始化）"]
  s6["0x403000  RELRO r--p（.init_array/.got 等，运行后只读）"]
  s7["0x402000  .rodata r--p（只读常量/字面量）"]
  s8["0x401150  .text  r-xp（机器指令）"]
  s9["0x400000  ELF 头  r--p"]
  s0 --> s1 --> s2 --> s3 --> s4 --> s5 --> s6 --> s7 --> s8 --> s9
```

> 这张图来自本机实际运行（非 PIE、x86-64 Linux）。地址是**虚拟地址**，不是物理地址。

## 2. 代码

`memory_layout.c` 定义各类对象并打印它们的地址，最后读取自己的 `/proc/self/maps`：

```c
int g_init = 42;          /* .data */
int g_zero;               /* .bss  */
const int g_const = 7;    /* .rodata */
int main(void)
{
    int local = 5;            /* 栈 */
    static int s_local = 9;   /* .data */
    static int s_local_zero;  /* .bss */
    const char *lit = "RODATA";/* 指针在栈，字面量在 .rodata */
    int *heap = malloc(sizeof(int)); /* 堆 */
    ...打印各地址 + /proc/self/maps...
}
```

另外两个小实验：

- `stack_direction.c`：层层调用，打印各层局部变量地址 → 看栈的生长方向。
- `heap_direction.c`：连续 `malloc`，打印地址与间距 → 看堆的生长方向与 chunk 开销。

## 3. 🧠 内存视角：每个对象住在哪（实测表）

| 对象 | 区域 | 实测地址 | 权限 | 生命周期 |
|---|---|---|---|---|
| `"RODATA"` 字面量 | `.rodata` | `0x40200c` | 只读 | 程序全程 |
| `g_const` | `.rodata` | `0x402008` | 只读 | 程序全程 |
| `g_init` | `.data` | `0x404058` | 读写 | 程序全程 |
| `s_local` | `.data` | `0x40405c` | 读写 | 程序全程 |
| `g_zero` | `.bss` | `0x40406c` | 读写（清零） | 程序全程 |
| `s_local_zero` | `.bss` | `0x404070` | 读写（清零） | 程序全程 |
| `local` | 栈 | `0x7ffe5c1cc474` | 读写 | 函数调用期间 |
| `heap`（malloc） | 堆 | `0x3c8652a0` | 读写 | 到 `free` 为止 |

注意顺序：**地址从低到高** 依次是 `.text → .rodata → RELRO → .data → .bss → 堆 → 共享库 → 栈`。

## 4. 节 → 段 → 权限（`/proc/self/maps` 的来历）

ELF 加载时按**段（segment）**映射，不是按单个 section。一个段可以包含多个 section：

```mermaid
flowchart LR
    subgraph P1["0x400000 r--p off=0"]
      A["ELF header"]
    end
    subgraph P2["0x401000 r-xp off=0x1000"]
      B[".init / .text / .fini"]
    end
    subgraph P3["0x402000 r--p off=0x2000"]
      C[".rodata / .eh_frame"]
    end
    subgraph P4["0x403000 r--p (RELRO)"]
      D[".init_array / .fini_array / .got"]
    end
    subgraph P5["0x404000 rw-p off=0x3000"]
      E[".data"]
      F[".bss（文件外，加载时清零）"]
    end
    P1 --> P2 --> P3 --> P4 --> P5
```

`/proc/self/maps` 每行格式：`起始-结束 权限 文件偏移 设备 inode 名字`。实测（节选）：

```text
00400000-00401000 r--p 00000000 ... memory_layout.out   # ELF 头
00401000-00402000 r-xp 00001000 ... memory_layout.out   # .text（可执行）
00402000-00403000 r--p 00002000 ... memory_layout.out   # .rodata
00403000-00404000 r--p 00002000 ... memory_layout.out   # RELRO
00404000-00405000 rw-p 00003000 ... memory_layout.out   # .data + .bss
3c865000-3c886000 rw-p 00000000 00:00 0            [heap]
709250600000-... r-xp ... /usr/lib/x86_64-linux-gnu/libc.so.6
...
7ffe5c1ad000-7ffe5c1cf000 rw-p 00000000 00:00 0    [stack]
ffffffffff600000-ffffffffff601000 --xp ...          [vsyscall]
```

关键点：

- **`.bss` 在 maps 里没有单独一行**：它属于最后那个 `rw-p` 段（`0x404000-0x405000`），
  文件里只加载到 `.data` 结束，剩下部分由内核**清零**（这就是 `.bss` 的“零”。
- `r-xp` = 可读可执行、`rw-p` = 可读写、`r--p` = 只读；最后一位 `p` = 私有映射。
- 共享库映射在很高的地址（`0x709...`），由动态链接器 `mmap` 进来（L06）。

## 5. 栈向下、堆向上（亲手验证）

### 栈：调用越深，地址越小

```text
$ ./stack_direction.out
main   &m = 0x7ffc26f46244
level1 &a = 0x7ffc26f46224   # 比 main 小 0x20
level2 &b = 0x7ffc26f46204   # 更小
level3 &c = 0x7ffc26f461e4   # 更小
```

每层调用，`rsp` 向**低地址**移动，所以局部变量地址递减 → **栈向下生长**。

### 堆：连续 malloc，地址递增

```text
$ ./heap_direction.out
a = 0xc1062a0
b = 0xc1062c0
c = 0xc1062e0
b - a = 32 字节
c - b = 32 字节
```

申请 16 字节，但相邻地址差 32 字节：多出来的 16 字节是 glibc `malloc` 的 **chunk 头部/对齐开销**
（L25 会深入堆的内部结构）。地址递增 → **堆向上生长**。

> 大块分配（超过阈值，通常 128KB）glibc 会改用 `mmap`，地址会跑到共享库附近，而不是 `[heap]`。

## 6. 为什么地址每次运行都不一样？（ASLR）

连续运行两次 `make aslr`：

```text
===== 第 1 次 =====
&g_init = 0x404058   (.data)      # 固定
&g_zero = 0x40406c   (.bss)       # 固定
&local  = 0x7fff40bad994 (stack)  # 变了
heap    = 0x396652a0  (heap)      # 变了
===== 第 2 次 =====
&g_init = 0x404058   (.data)      # 固定
&g_zero = 0x40406c   (.bss)       # 固定
&local  = 0x7fffb64d55d4 (stack)  # 变了
heap    = 0x929a2a0   (heap)      # 变了
```

- 本程序用 `-no-pie` 编译：代码/数据固定在 `0x400000` 起，所以 `.data/.bss` 两次相同。
- **栈和堆受 ASLR（地址空间布局随机化）影响**，每次进程启动位置不同。
- 默认的 **PIE** 程序连 `.text/.data` 也会被随机化到高地址。`-no-pie` 只是为了教学时地址稳定。

### 分页（虚拟地址的底层）

虚拟地址不是直接对应物理内存，而是经页表翻译。x86-64 常用 4 级页表、4KB 页，48 位虚拟地址拆分：

```mermaid
packet-beta
title x86-64 4 级页表：48 位虚拟地址
0-11: "页内偏移 12 位（4KB 页）"
12-20: "PT 索引 9 位"
21-29: "PD 索引 9 位"
30-38: "PDPT 索引 9 位"
39-47: "PML4 索引 9 位"
```

所以你看到的所有地址都是**虚拟地址**；不同进程可以有相同的虚拟地址，映射到不同物理页。

## 7. 编译与观察

```bash
cd study/L08_memory_layout

make            # 构建三个示例
make run        # 打印各类对象地址 + /proc/self/maps
make stack      # 栈生长方向
make heap       # 堆生长方向
make aslr       # 连跑两次，对比栈/堆随机化
make inspect    # size / objdump -h / 运行三个示例
```

## 8. 真实输出（节选）

`size memory_layout.out`：

```text
   text    data     bss     dec     hex filename
   2673     616      24    3313     cf1 memory_layout.out
```

`objdump -h`（节 VMA，节选）：

```text
 14 .text    000002ae  0000000000401150 ...
 16 .rodata  0000019c  0000000000402000 ...
 24 .data    00000018  0000000000404048 ...
 25 .bss     00000018  0000000000404060 ...
```

与程序打印的地址对照：`&g_const=0x402008` 落在 `.rodata`，`&g_init=0x404058` 落在 `.data`，
`&g_zero=0x40406c` 落在 `.bss`——完全吻合。

## 9. 常见坑

- **返回局部变量地址**：函数返回后栈帧失效，得到**悬空指针**，再用就是未定义行为。
- **地址不可移植**：上面每个地址只对本次编译/本次运行成立，别写进代码逻辑。
- **不要越界写栈/堆**：会破坏返回地址或 malloc 元数据；用 `-fsanitize=address` 排查。
- **`.bss` 不是不占内存**：它不占**文件**，但运行时照样占进程内存（而且被清零）。
- **栈很小（通常 8MB）**：大数组别放栈上（`int a[10000000]` 会栈溢出），应放堆或做成全局。

## 10. 练习（答案在 `answer/`）

1. 去掉 Makefile 里的 `-fno-pie -no-pie`（恢复默认 PIE），重新编译运行，比较 `&g_init`、`&main` 是否还固定，解释原因。
2. 把 `memory_layout.c` 里的小 `malloc(sizeof(int))` 换成 `malloc(1024 * 1024)`（1MB），
   在 `/proc/self/maps` 里观察它落在 `[heap]` 还是匿名 `mmap` 区域。
3. 解释：为什么 `/proc/self/maps` 里**看不到**单独一行叫 `.bss`？

<details>
<summary>参考答案</summary>

1. 默认 PIE 下，可执行文件被映射到高地址且每次随机（ASLR），`&g_init`、`&main` 都不再固定；
   因为 PIE 让代码/数据位置无关，加载时可以放到任意随机基址。`-no-pie` 才固定在 `0x400000` 起。

2. 1MB 超过 glibc 的 mmap 阈值（默认约 128KB），会走 `mmap`。本机实测大块地址在
   单独的匿名映射区（如 `0x7142c3ce0010`，对应一行 `0x7142c3ce0000-... rw-p 00000000`），
   而不在 `[heap]`（`0x0ba63000-...`）里。

3. `.bss` 是 `NOBITS`，文件里没有内容。加载器把 `.data` 所在的可写段映射出来时，
   文件只覆盖到 `.data` 末尾，`.bss` 部分位于同一段内、超出文件长度的区域，由内核清零。
   所以 maps 里只有整段 `rw-p`，没有单独的 `.bss` 行。

</details>

## 11. 小结（第 1 批收官）

- 进程地址空间：`.text → .rodata → RELRO → .data → .bss → 堆 → 共享库 → 栈`。
- **栈向下、堆向上**；`.bss` 不占文件、运行时清零；共享库由加载器 `mmap`。
- 节按**段**映射，段有权限（`r-xp/rw-p/r--p`）；地址是虚拟地址，经页表翻译。
- `-no-pie` 固定地址便于观察；默认 PIE + ASLR 让地址随机化。
- 到这里，你已经能回答：**「一个 C 概念在内存里长什么样、在哪、活多久」**。
  下一批（L09+）进入「数据类型的内存真相」：整型补码、IEEE754、对齐、字节序等。

## 🍎🧩 跨平台差异

- **macOS**：用 `vmmap <pid>` 或 `otool -l` 看内存；没有 `/proc`，用 `mach_vm_region`；可执行是 Mach-O。
- **Windows**：用 VMMap / Process Explorer；PE 段与 ELF 段不同；`VirtualQuery` 查看区域。
- **ARM64**：地址空间布局类似（栈高、堆低），页大小可能是 4KB/16KB/64KB；页表级数依配置而定（常见 4 级，48 位）。
- 具体数值地址与权限因系统/编译选项而异，但**分区结构与生长方向**是通用的。
