# L16 · 栈帧与调用约定：用 gdb 亲眼看清

## 学习目标

- 看懂函数序（prologue）/ 尾声（epilogue）：`push rbp; mov rbp,rsp; ... pop rbp; ret`。
- 用 gdb 的 `bt / info frame / info registers / x` 观察**返回地址、保存的 rbp、局部变量**。
- 理解 **red zone**：叶子函数可以不动 `rsp` 就用 `rbp` 下方的一小片空间。
- 知道 `leave` 与 `sub rsp,N` 的对齐作用。

## 前置知识

- L15 参数传递；L08 栈向下生长。

## 1. 栈帧的标准结构

```mermaid
block-beta
  columns 1
  n1["高地址"]
  args["第 7/8... 个参数（若有）"]
  ret["返回地址 return address（call 自动压入）"]
  oldrbp["保存的旧 rbp（push rbp）"]
  fp["← rbp 指向这里（帧指针）"]
  locals["局部变量 / 溢出到栈的参数 / 临时值"]
  sp["← rsp 指向这里（栈顶，向下生长）"]
  n2["低地址"]
  n1 --> args --> ret --> oldrbp --> fp --> locals --> sp --> n2
```

函数序（prologue）典型三条：

```asm
push rbp          # 保存调用者的 rbp
mov  rbp, rsp     # 建立新帧
sub  rsp, N       # 为局部变量预留空间（N 还会保证 16 字节对齐）
```

尾声（epilogue）：

```asm
leave             # 等价于 mov rsp, rbp; pop rbp
ret               # 弹出返回地址并跳回
```

## 2. 本课实测：callee 的栈帧

`callee(a=10, b=3)` 里 `sum=13`、`diff=7`。在 `return sum * diff;` 处断下：

```text
(gdb) bt
#0  callee (a=10, b=3) at stack_frame.c:31
#1  0x000055555555519d in caller () at stack_frame.c:38
#2  0x00005555555551b0 in main () at stack_frame.c:43

(gdb) info registers rbp rsp rip
rbp   0x7fffffffd6c0
rsp   0x7fffffffd6c0
rip   0x55555555516b <callee+34>

(gdb) print a
$1 = 10
(gdb) print b
$2 = 3
(gdb) print sum
$3 = 13
(gdb) print diff
$4 = 7
```

帧内内存（注意 `rbp-8` 那个 8 字节字）：

```text
(gdb) x/12gx $rbp-16
0x7fffffffd6b0: 0x0000000000000000  0x0000000d00000007
0x7fffffffd6c0: 0x00007fffffffd6e0  0x000055555555519d   <- saved rbp, return addr
0x7fffffffd6d0: 0x0000000000000000  0x0000000a00000003
...
```

`0x0000000d00000007` 拆开（小端）：

- 低 4 字节 `0x00000007` = `diff` = 7（在 `rbp-8`）
- 高 4 字节 `0x0000000d` = `sum` = 13（在 `rbp-4`）

`rbp+0` 是保存的旧 `rbp`（`0x7fffffffd6e0`），`rbp+8` 是返回地址（`0x55555555519d`，
正好等于 `bt` 里 `caller` 的地址）。

## 3. 有意思的发现：`rsp == rbp`（red zone）

本例 `callee` 是**叶子函数**（不再调用别人），汇编里**没有 `sub rsp,N`**：

```asm
callee:
	push	rbp
	mov	rbp, rsp
	mov	DWORD PTR -20[rbp], edi
	mov	DWORD PTR -24[rbp], esi
	...
	mov	DWORD PTR -4[rbp], eax    # sum
	...
	mov	DWORD PTR -8[rbp], eax    # diff
	pop	rbp
	ret
```

局部变量放在 `rbp-4/-8/-20/-24`，都在 `rsp` 下方。这利用了 x86-64 的 **red zone**：
`rsp` 下方 128 字节是「安全区」，叶子函数（且不处理信号）可以不动 `rsp` 直接用。

作为对比，`caller` 因为要 `call callee`，会 `sub rsp, 16`：

```asm
caller:
	push	rbp
	mov	rbp, rsp
	sub	rsp, 16
	...
	call	callee
	leave
	ret
```

`sub rsp,16` 既给 `x/y` 留空间，也保证调用前 `rsp` 满足 16 字节对齐（ABI 要求）。

## 4. 🧠 内存视角（本机真实地址）

```mermaid
block-beta
  columns 1
  h["0x7fffffffd6d0  caller 帧附近"]
  r["0x7fffffffd6c8  返回地址 0x55555555519d"]
  b["0x7fffffffd6c0  保存的旧 rbp 0x7fffffffd6e0  ← rbp"]
  s["0x7fffffffd6bc  sum = 13"]
  d["0x7fffffffd6b8  diff = 7"]
  a2["0x7fffffffd6ac  a = 10"]
  b2["0x7fffffffd6a8  b = 3"]
  note["rsp == rbp（red zone 内放局部变量）"]
  h --> r --> b --> s --> d --> a2 --> b2 --> note
```

## 5. 调用链与返回地址

```mermaid
sequenceDiagram
    participant M as main
    participant C as caller
    participant E as callee
    M->>C: call caller
    C->>E: call callee
    Note over E: rbp 指向保存的 caller.rbp<br/>[rbp+8] = 返回 caller 的地址
    E-->>C: ret（弹出返回地址，rsp 回到 caller）
    C-->>M: ret
```

`bt` 能一路回溯，靠的就是每个栈帧里保存的「旧 rbp」形成链，以及返回地址。

## 6. 编译与观察

```bash
cd study/L16_stack_frame
make            # stack_frame.out
make run        # 运行
make asm        # 生成汇编
make gdb        # gdb 批处理：bt / info frame / 寄存器 / 内存
make inspect    # 运行 + callee 汇编 + gdb
```

## 7. 真实输出（本机实测）

```text
$ ./stack_frame.out
r = 91
```

`bt` / `info frame` / 内存见上文第 2、4 节。

## 8. 常见坑

- **缓冲区溢出覆盖返回地址**：往栈上数组越界写，可能改掉 `[rbp+8]` 的返回地址，导致崩溃或被利用。
- **栈保护 canary**：默认 `-fstack-protector-strong` 会放一个 canary；本课为方便观察用了 `-fno-stack-protector`。
- **别依赖具体偏移**：`rbp-4` 还是 `rbp-8` 由编译器和优化等级决定。
- **返回局部变量地址**：函数返回后栈帧失效，得到悬空指针。
- **red zone 不是万能的**：信号处理、递归（非叶子）等场景需要显式 `sub rsp`。
- **对齐**：调用前 `rsp` 要 16 字节对齐，否则某些 SSE 指令会崩。

## 9. 练习（答案在 `answer/`）

1. 在 gdb 里 `x/4gx $rbp`，指出哪个是保存的 rbp、哪个是返回地址，并和 `bt` 对照。
2. 在 `caller` 里下断点，查看 `[rbp+8]` 返回地址指向 `main` 的哪里。
3. 用 `-fstack-protector-all` 编译，在汇编里找到从 `fs:40` 读取的 canary，并解释它防的是什么。

<details>
<summary>参考答案</summary>

1. `x/4gx $rbp`：第 0 个 8 字节是 saved rbp，第 1 个是返回地址；本课返回地址 `0x...519d` 与 `bt` 的 `#1` 一致。
2. 在 `caller` 断下后 `x/1gx $rbp+8`，得到返回 `main` 的地址，`bt` 里 `#1` 为 `main`。
3. 汇编出现 `mov rax, QWORD PTR fs:40`（`fs:0x28` 是 canary）以及使用前的比较 `sub rdx, QWORD PTR fs:40`。
   它防的是栈缓冲区溢出**改写返回地址**：函数返回前检查 canary 是否被改，被改就 `__stack_chk_fail` 终止。

</details>

## 10. 小结

- 栈帧 = 返回地址 + 保存的 rbp + 局部变量/溢出参数。
- `push rbp; mov rbp,rsp` 建立帧；`leave; ret` 拆除。
- 叶子函数可能用 **red zone** 而不动 `rsp`；调用前要保证 `rsp` 16 字节对齐。
- gdb 的 `bt`、`info frame`、`x/…` 是看栈帧的利器。
- 下一课 L17：递归与栈溢出。

## 🍎🧩 跨平台差异

- **Windows x64**：有「影子空间」，`sub rsp, 0x28` 之类，帧布局与 System V 不同。
- **ARM64**：帧指针常用 `x29`，返回地址在 `x30`（可能保存到栈），没有 x86 的 red zone。
- **调试器**：macOS 常用 `lldb`（命令相近：`bt`、`frame info`、`memory read`）。
- canary 机制各平台/编译器不同，但目的一致：检测栈溢出。
