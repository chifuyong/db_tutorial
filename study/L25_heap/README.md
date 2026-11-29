# L25 · 动态内存与堆：malloc / free / realloc

## 学习目标

- 掌握 `malloc / calloc / realloc / free` 的语义与常见错误。
- 看懂 glibc 堆块的**元数据、对齐、chunk 开销**。
- 理解为什么连续分配地址不一定单调（会复用已释放的块）。
- 用 **AddressSanitizer** 亲手抓出 UAF / 越界 / double free / 泄漏。

## 前置知识

- L08 内存布局；L17 ASan 栈溢出；L22 对齐。

## 1. 四个函数

| 函数 | 作用 | 注意 |
|---|---|---|
| `malloc(n)` | 申请 `n` 字节，**不初始化** | 检查返回值是否为 `NULL` |
| `calloc(n, size)` | 申请 `n*size` 字节并**清零** | 适合数组 |
| `realloc(p, n)` | 把 `p` 调整到 `n` 字节，**可能搬移** | 失败时原指针仍有效 |
| `free(p)` | 释放 | `free(NULL)` 安全；不能重复 free |

## 2. 堆块的真实结构（glibc）

`malloc` 返回的指针**前面**有块头（chunk header）：

```mermaid
block-beta
  columns 1
  prev["prev_size（前一个块空闲时才有意义）"]
  size["size：本块大小 + 低 3 位标志"]
  user["user data：malloc 返回的指针指向这里"]
  prev --> size --> user
```

`size` 字段的低 3 位是标志位：

```mermaid
packet-beta
title glibc chunk 的 size 字段（size_t）
0: "PREV_INUSE (bit0)"
1: "IS_MMAPPED (bit1)"
2: "NON_MAIN_ARENA (bit2)"
3-63: "块大小（按 16 字节对齐）"
```

实测：申请 16 字节时

```text
malloc_usable_size(p) = 24 字节（块的实际可用大小）
chunk size 字段 = 0x21（低 3 位是标志位）
```

`0x21` 的低位 `1` 是 `PREV_INUSE`，真正的 size 是 `0x20 = 32` 字节（包含头部/对齐开销）。
所以「请求 16 字节」实际占用更多。

## 3. 地址不一定递增：会复用空闲块

```text
a = 0x629672a3a2d0
b = 0x629672a3a2b0
d = 0x629672a3a2f0
b - a = -32 字节（请求 16，实际差更多）
d - b = 64 字节
a % 16 = 0, b % 16 = 0（对齐）
```

这里前面 `free` 过一些块，`malloc` 会**复用**它们，所以地址可能比之前的更小。
L08 里“堆向高地址长”讲的是堆顶（brk）方向；块级分配受 free list 影响，不一定单调。

## 4. 🧠 内存视角

| 对象 | 区域 | 生命周期 | 谁负责释放 |
|---|---|---|---|
| 局部数组 `int a[10]` | 栈 | 函数调用期间 | 自动 |
| `malloc` 的块 | 堆 | 从 malloc 到 free | **你** |
| 全局/静态变量 | `.data/.bss` | 全程 | 不需要 |
| 字符串字面量 | `.rodata` | 全程 | 不需要 |

- 堆适合「大小运行时决定 / 要跨函数存活」的数据。
- 堆分配更慢、可能碎片化，但容量大、生命周期自由。
- `realloc` 可能把数据搬到新地址，**旧指针随即失效**。

## 5. 用 ASan 抓四类错误（本机实测）

```text
--- uaf ---
ERROR: AddressSanitizer: heap-use-after-free on address ...
SUMMARY: AddressSanitizer: heap-use-after-free ... bugs.c:29 in use_after_free

--- overflow ---
ERROR: AddressSanitizer: heap-buffer-overflow on address ...
SUMMARY: AddressSanitizer: heap-buffer-overflow ... bugs.c:41 in heap_overflow

--- double_free ---
ERROR: AddressSanitizer: attempting double-free on ...
SUMMARY: AddressSanitizer: double-free ... in free

--- leak ---
SUMMARY: AddressSanitizer: 300 byte(s) leaked in 3 allocation(s).
```

## 6. 编译与观察

```bash
cd study/L25_heap
make
make run        # 正常示例
make bugs       # 依次触发 4 种错误（ASan 报告）
make inspect    # 正常示例 + 4 种错误的摘要
```

## 7. 常见坑

- **不检查 `malloc` 返回值**：内存不足会返回 `NULL`，解引用即崩。
- **内存泄漏**：申请后忘记 `free`，长期运行会耗尽内存。
- **use-after-free**：`free` 后继续用指针（读/写都错）。
- **double free**：同一个指针 `free` 两次，堆元数据被破坏。
- **越界写**：`malloc(8)` 却写 16 字节，踩坏相邻块头。
- **`realloc` 用法错误**：
  ```c
  p = realloc(p, n);      /* 若失败，p 变 NULL，原内存泄漏 */
  ```
  应先存到临时变量，成功后再赋值。
- **`free` 非堆指针**：`free(&local)`、`free(p+1)` 都是错的。
- **`malloc(0)`**：返回值可能是 `NULL` 也可能非 `NULL`，别依赖。

## 8. 练习（答案在 `answer/`）

1. 用 `malloc + realloc` 实现一个可增长的动态数组（push_back），最后 `free`。
2. 指出并修复下面代码的错误：
   ```c
   int *p = malloc(4 * sizeof(int));
   p = realloc(p, 8 * sizeof(int));
   free(p);
   free(p);
   ```
3. 解释 `chunk size = 0x21` 的含义，以及为什么 `malloc_usable_size` 大于请求字节数。

<details>
<summary>参考答案</summary>

1. 维护 `cap/len`，满了就 `realloc(cap*2)`，见 answer。
2. `realloc` 应先用临时变量；末尾重复 `free`。修正版见 answer。
3. `0x21` 低 3 位是标志（bit0=PREV_INUSE），实际块大小 `0x20=32` 字节；
   可用区要扣掉头部/对齐，但 24 > 16 是因为块按 16 对齐后有余量。

</details>

## 9. 小结

- `malloc/calloc/realloc/free` 管理堆；谁申请谁释放。
- 堆块有头部元数据、按 16 对齐，实际占用大于请求。
- 释放后的块会被复用，分配地址不一定单调。
- ASan 能精准定位 UAF / 越界 / double free / 泄漏。
- 下一课 L26：系统化地用 gdb + ASan 调试内存问题。

## 🍎🧩 跨平台差异

- glibc 的 chunk 结构是**实现细节**，别的 libc（musl、macOS、Windows）不同，别依赖 `malloc_usable_size`/块头格式。
- `malloc(0)`、`realloc(p,0)` 的行为细节各实现可能不同。
- ASan 在 GCC/Clang 都有；MSVC 用 `/fsanitize=address`。
