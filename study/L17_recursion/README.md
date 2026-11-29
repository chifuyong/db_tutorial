# L17 · 递归与栈溢出

## 学习目标

- 理解递归的**代价**：每深入一层就多一个栈帧。
- 用 `ulimit -s` 和 AddressSanitizer 亲眼看到**栈溢出**。
- 分清**普通递归**与**尾递归**，知道尾递归在 `-O2` 下常被优化成循环。
- 会估算「栈能撑多少层」。

## 前置知识

- L16 栈帧；L15 函数调用。

## 1. 递归就是不断压栈

```mermaid
sequenceDiagram
    participant F3 as fact(3)
    participant F2 as fact(2)
    participant F1 as fact(1)
    F3->>F2: 3 * fact(2)
    F2->>F1: 2 * fact(1)
    F1-->>F2: 返回 1
    F2-->>F3: 返回 2
    F3-->>F3: 返回 6
```

每层 `fact(n)` 都要保留自己的 `n` 和返回地址，直到内层返回后才能真正计算 `n * ...`。
所以递归深度 = 同时存在的栈帧数。

```mermaid
block-beta
  columns 1
  f3["fact(3) 的栈帧（n=3，等内层）"]
  f2["fact(2) 的栈帧（n=2，等内层）"]
  f1["fact(1) 的栈帧（返回 1）"]
  f3 --> f2 --> f1
```

## 2. 普通递归 vs 尾递归

```c
/* 普通递归：递归调用后还要乘 n */
unsigned long long fact(int n) {
    if (n <= 1) return 1;
    return (unsigned long long)n * fact(n - 1);
}

/* 尾递归：递归调用是最后一步，返回值直接透传 */
unsigned long long sum_tail(int n, unsigned long long acc) {
    if (n == 0) return acc;
    return sum_tail(n - 1, acc + n);
}
```

- `fact`：调用返回后还要做乘法，**必须保留当前帧**。
- `sum_tail`：调用返回后没有别的事，当前帧可以丢弃 → 编译器可转成循环。

`-O2` 下 `sum_tail` 实测确实变成了循环（没有 `call sum_tail`）：

```asm
sum_tail:
	...
	jmp	.L15
.L16:
	sub	rdx, 1
.L15:
	add	rax, rcx
	mov	rcx, rdx
	cmp	rdx, rsi
	jne	.L16
	ret
```

> 注意：C 标准**不保证**尾调用优化（TCO）。GCC/Clang 在优化开启时通常做，但不要把它当语言特性依赖。

## 3. 栈溢出：亲眼看到崩溃

`stack_overflow.c` 每层递归分配 `volatile char pad[1024]`（1KB），且没有终止条件。

本机默认栈上限：

```text
$ ulimit -s
8192        # KB，即 8MB
```

把栈限制为 1MB 再跑：

```text
$ bash -c 'ulimit -s 1024; ./stack_overflow.out'
Segmentation fault (core dumped)
exit=139
```

用 AddressSanitizer 跑（默认 8MB 栈），会给出清晰的 `stack-overflow` 诊断：

```text
==17140==ERROR: AddressSanitizer: stack-overflow on address 0x7ffdc17fabe8
    #0 ... in recurse stack_overflow.c:20
    #1 ... in recurse stack_overflow.c:25
    #2 ... in recurse stack_overflow.c:25
    ...
SUMMARY: AddressSanitizer: stack-overflow stack_overflow.c:20 in recurse
```

## 4. 🧠 内存视角

| 东西 | 位置 | 说明 |
|---|---|---|
| `recurse` 的机器码 | `.text` | 所有调用共用同一份代码 |
| 每层 `pad[1024]` | 栈 | 每层各一份，累计到超出栈上限 |
| `depth`（全局） | `.data` | 所有层共享同一个变量 |
| 返回地址、保存的 rbp | 每层栈帧 | 递归返回时逐层弹出 |

估算层数：`栈大小 / 每帧大小`。
例如 1MB 栈、每帧约 1KB → 约 1000 层就崩；8MB 栈 → 约 8000 层。
（实际每帧还有返回地址、对齐等开销，所以更少。）

## 5. 编译与观察

```bash
cd study/L17_recursion
make            # 构建三个程序
make run        # 正常运行递归示例
make overflow   # ulimit -s 1024 触发段错误
make overflow_asan  # ASan 诊断栈溢出
make asm        # 生成 -O2 汇编，看 sum_tail 变循环
make inspect    # 运行 + sum_tail 汇编 + ASan 关键输出
```

## 6. 真实输出（本机实测）

正常运行：

```text
fact( 0) = 1
fact( 1) = 1
...
fact(10) = 3628800
sum_rec(100)      = 5050
sum_tail(100, 0)  = 5050
```

栈溢出：

```text
当前栈上限（默认）：8192 KB
下面把栈限制为 1024 KB 再运行：
Segmentation fault (core dumped)
exit=139
```

## 7. 常见坑

- **没有终止条件 / 终止条件写错**：无限递归，必崩。
- **递归太深**：即使有终止条件，深度太大也会栈溢出。
- **每层局部变量太大**：`int a[100000]` 放栈上，一层就爆；应放堆或改迭代。
- **误以为尾递归一定优化**：C 标准不保证，`-O0` 下照样压栈。
- **递归求斐波那契指数级重复计算**：要么记忆化，要么改迭代。
- **栈大小因平台/线程而异**：主线程常见 8MB，线程栈可能更小。

## 8. 练习（答案在 `answer/`）

1. 若栈上限 8MB、每帧约 1KB，估算最多能递归多少层？实际用 `ulimit` 验证。
2. 把 `fact` 改写成迭代版本，对比 `-O2` 汇编里是否还有 `call`。
3. 解释：为什么 `-O2` 能把 `sum_tail` 变成循环，却不能把 `fact` 变成循环？

<details>
<summary>参考答案</summary>

1. `8MB / 1KB ≈ 8192` 层上限，实际因返回地址/对齐更少（大约几千层）。
2. 迭代版没有递归调用，汇编里只有循环跳转，没有 `call fact`。
3. 尾递归在调用返回后无待办工作，可复用当前帧直接跳回函数开头（变成循环）；
   `fact` 返回后还要乘 `n`，必须保留每层的 `n`，所以无法简单消除帧。

</details>

## 9. 小结

- 递归每层都有栈帧，深度受栈大小限制。
- 栈溢出表现为段错误；ASan 能给出 `stack-overflow` 诊断。
- 尾递归在优化下可变成循环，但标准不保证。
- 深层递归优先考虑迭代或显式栈；大数组放堆。
- 下一批 L18+：指针与数组、结构体对齐、堆与内存调试。

## 🍎🧩 跨平台差异

- **栈上限**：Linux 主线程常见 8MB（`ulimit -s`），macOS 常见 8MB，Windows 默认 1MB（线程栈由链接器/`CreateThread` 指定）。
- **ASan**：GCC/Clang 都支持 `-fsanitize=address`；MSVC 用 `/fsanitize=address`。
- **尾调用优化**：GCC/Clang 在 `-O2` 常做；不同编译器/优化等级行为不同。
- 递归深度上限与 ABI、帧大小、是否有栈保护/canary 都有关。
