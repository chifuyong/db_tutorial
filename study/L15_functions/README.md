# L15 · 函数：参数传递与返回值（System V AMD64 调用约定）

## 学习目标

- 记住 x86-64 Linux 的整型/指针参数寄存器顺序：`rdi, rsi, rdx, rcx, r8, r9`。
- 看懂**第 7 个及以后的参数放在栈上**，返回值放在 `rax`。
- 看懂指针参数：地址在 `rdi`，函数通过 `[rax]/[rdi]` 读写调用者的内存。
- 知道优化后简单函数会被内联成 `lea`。

## 前置知识

- L03 汇编基础；L08 栈；L14 控制流。

## 1. 调用约定速查

| 用途 | 位置 |
|---|---|
| 第 1~6 个整型/指针参数 | `rdi, rsi, rdx, rcx, r8, r9` |
| 第 7 个及以后 | **栈**（`[rbp+16]`, `[rbp+24]`, `[rbp+32]` …） |
| 返回值 | `rax` |
| 栈顶 / 帧指针 | `rsp` / `rbp` |

```mermaid
sequenceDiagram
    participant M as main
    participant A as add8
    M->>A: push h（第8个，先压栈）
    M->>A: push g（第7个）
    M->>A: rdi..r9 = a..f
    M->>A: call add8
    Note over A: 通过 rbp+16 读 g，rbp+24 读 h
    A-->>M: 返回值在 rax
```

## 2. 两个参数：全部走寄存器

`int add(int a, int b)` 的 `-O0` 汇编：

```asm
add:
	push	rbp
	mov	rbp, rsp
	mov	DWORD PTR -4[rbp], edi    # a <- edi
	mov	DWORD PTR -8[rbp], esi    # b <- esi
	mov	edx, DWORD PTR -4[rbp]
	mov	eax, DWORD PTR -8[rbp]
	add	eax, edx
	pop	rbp
	ret                               # 返回值已在 eax
```

## 3. 八个参数：后两个上栈

`int add8(a,b,c,d,e,f,g,h)`：前 6 个进寄存器，`g/h` 在栈上，`[rbp+16]`、`[rbp+24]`：

```asm
add8:
	push	rbp
	mov	rbp, rsp
	mov	DWORD PTR -4[rbp], edi     # a
	mov	DWORD PTR -8[rbp], esi     # b
	mov	DWORD PTR -12[rbp], edx    # c
	mov	DWORD PTR -16[rbp], ecx    # d
	mov	DWORD PTR -20[rbp], r8d    # e
	mov	DWORD PTR -24[rbp], r9d    # f
	...
	mov	eax, DWORD PTR 16[rbp]     # g（第 7 个，在栈上）
	add	edx, eax
	mov	eax, DWORD PTR 24[rbp]     # h（第 8 个）
	add	eax, edx
	pop	rbp
	ret
```

## 4. 🧠 内存视角：add8 的栈帧

```mermaid
block-beta
  columns 1
  h["rbp+24：h（第 8 个参数）"]
  g["rbp+16：g（第 7 个参数）"]
  ra["rbp+8：返回地址"]
  rb["rbp+0：调用者的旧 rbp"]
  f["rbp-4 .. rbp-24：a,b,c,d,e,f 被 -O0 存到栈上"]
  h --> g --> ra --> rb --> f
```

- 参数 1–6 先在**寄存器**里，`-O0` 为了方便调试会再存到栈上。
- 参数 7 及以后**必须**通过栈传（寄存器只有 6 个）。
- 函数返回后，这些栈空间就失效（被下一次调用复用）。

## 5. 指针参数：传的是地址

`void inc_ptr(int *p)`：

```asm
inc_ptr:
	mov	QWORD PTR -8[rbp], rdi    # 指针 p 在 rdi（8 字节）
	mov	rax, QWORD PTR -8[rbp]
	mov	eax, DWORD PTR [rax]      # 读 *p
	lea	edx, 1[rax]               # *p + 1
	mov	rax, QWORD PTR -8[rbp]
	mov	DWORD PTR [rax], edx      # 写回 *p
	ret
```

所以 `inc_ptr(&v)` 能修改 `main` 里的 `v`——因为函数拿到的是 `v` 的**地址**。

## 6. 优化：函数被内联

`-O2` 下 `add` 变成一条 `lea`：

```asm
add:
	lea	eax, [rdi+rsi]
	ret
```

调用点甚至可能直接把函数体展开到 `main` 里，不再有 `call add`。
这解释了为什么「函数调用有开销」在优化后不一定成立。

## 7. 编译与观察

```bash
cd study/L15_functions
make            # functions.out
make run        # 运行
make asm        # 生成 functions.s
make inspect    # 运行 + add/add8/inc_ptr 汇编
```

## 8. 真实输出（本机实测）

```text
add(2,3)          = 5
add6(1..6)        = 21
add8(1..8)        = 36
inc_ptr: v        = 11
```

## 9. 常见坑

- **隐式声明**：C99 起调用未声明函数是错误/未定义行为；先声明再调用。
- **声明与定义不一致**：参数类型/个数不匹配会导致灾难（尤其跨文件时）。
- **参数过多**：超过 6 个整型参数要走栈，性能与可读性都变差。
- **结构体按值传递**：ABI 复杂（可能拆到多个寄存器/栈），大结构体应按指针传。
- **返回局部变量地址**：函数返回后栈帧失效，返回的指针是悬空的。
- **函数指针**：`int (*f)(int,int) = add;` 调用时同样走调用约定。

## 10. 练习（答案在 `answer/`）

1. 写 `add9`（9 个参数），用 `-S` 观察第 7/8/9 个参数分别从 `rbp+?` 读取。
2. 写 `void swap(int *a, int *b)`，交换调用者的两个变量，并解释指针参数的作用。
3. 用 `-O2` 生成 `add` 的汇编，解释为什么它变成了 `lea`。

<details>
<summary>参考答案</summary>

1. 第 7/8/9 个分别在 `[rbp+16]`、`[rbp+24]`、`[rbp+32]`。
2. `swap` 通过 `rdi/rsi` 拿到两个地址，读写 `[rdi]/[rsi]` 即可交换；调用者是按地址传参。
3. `lea eax, [rdi+rsi]` 一条指令完成「rdi + rsi 送 eax」，比 `mov`+`add` 更省，且无需栈。

</details>

## 11. 小结

- 前 6 个整型/指针参数走 `rdi..r9`，第 7 个起走栈，返回值在 `rax`。
- 指针参数传地址，函数通过解引用修改调用者内存。
- `-O0` 会把寄存器参数落到栈上便于调试；`-O2` 会内联/化简。
- 下一课 L16：用 gdb 亲眼查看栈帧结构。

## 🍎🧩 跨平台差异

- **Windows x64**：前 4 个参数是 `rcx, rdx, r8, r9`（不是 rdi/rsi），且有 32 字节「影子空间」。
- **ARM64 (AAPCS64)**：参数用 `x0`–`x7`，返回 `x0`，第 9 个起走栈。
- **macOS x86-64**：与 Linux 同属 System V ABI，寄存器约定一致。
- 结构体/浮点的传参规则各 ABI 不同，跨语言/跨平台务必查对应 ABI 文档。
