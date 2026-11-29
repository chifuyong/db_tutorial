# L14 · 控制流：if / 循环 / switch 的汇编形态

## 学习目标

- 看懂 `if/else` 编译成 **`cmp` + 条件跳转**。
- 看懂 `for/while` 编译成 **初始化 + 条件 + 循环体 + 跳回**。
- 理解 `switch` 的两种实现：**跳转表（jump table）** 与 **逐项比较**。
- 知道优化器会把简单逻辑换成 `cmove`、`bsr` 等指令。

## 前置知识

- L03 汇编基础；L13 位运算。

## 1. if/else → 比较 + 条件跳转

```mermaid
flowchart TD
    A["cmp x, 0"] --> B{"x < 0 ?"}
    B -- yes --> C["return -1"]
    B -- no --> D{"x == 0 ?"}
    D -- yes --> E["return 0"]
    D -- no --> F["return 1"]
```

`-O0` 实测（`classify`，节选）：

```asm
cmp	DWORD PTR -4[rbp], 0
jns	.L2            # 非负则跳到 .L2
mov	eax, -1
jmp	.L3
.L2:
cmp	DWORD PTR -4[rbp], 0
jne	.L4
mov	eax, 0
jmp	.L3
.L4:
mov	eax, 1
```

结果统一放在 `eax` 里返回。

## 2. 循环 → 初始化 + 条件 + 跳回

`for (int i = 1; i <= n; i++) s += i;` 的 `-O0` 形态（节选）：

```asm
mov	DWORD PTR -4[rbp], 0        # s = 0
mov	DWORD PTR -8[rbp], 1        # i = 1
jmp	.L6
.L7:
mov	eax, DWORD PTR -8[rbp]
add	DWORD PTR -4[rbp], eax      # s += i
add	DWORD PTR -8[rbp], 1        # i++
.L6:
mov	eax, DWORD PTR -8[rbp]
cmp	eax, DWORD PTR -20[rbp]     # i <= n ?
jle	.L7
```

## 3. switch：跳转表 vs 逐项比较

### 密集 case（0..5）→ 跳转表

`-O2` 的 `switch_dense`：

```asm
switch_dense:
	mov	eax, -1
	cmp	edi, 5
	ja	.L18                    # x > 5 直接返回 -1
	mov	edi, edi
	lea	rax, CSWTCH.5[rip]      # 跳到表地址
	mov	eax, DWORD PTR [rax+rdi*4]  # 等价于 table[x]
.L18:
	ret
```

表就在 `.rodata`：

```text
CSWTCH.5:
	.long	10
	.long	99
	.long	5
	.long	77
	.long	33
	.long	1
```

```mermaid
flowchart LR
    X["x"] --> C{"0 <= x <= 5 ?"}
    C -- no --> D["return -1"]
    C -- yes --> T["CSWTCH.5[x]<br/>（.rodata 里的 int 数组）"]
    T --> R["返回 table[x]"]
```

> 注意：GCC 即使 `-O0` 也可能把密集 `switch` 降成跳转表（本机实测 `notrack jmp rax`）。

### 稀疏 case（1,10,100,1000）→ 比较链 / 比较树

`-O0` 是逐项比较：

```asm
cmp	DWORD PTR -4[rbp], 1000
je	.L24
...
cmp	DWORD PTR -4[rbp], 100
je	.L26
cmp	DWORD PTR -4[rbp], 1
je	.L27
cmp	DWORD PTR -4[rbp], 10
je	.L28
```

`-O2` 进一步用 `cmp` + `cmove`（条件传送，避免分支预测失败）：

```asm
switch_sparse:
	cmp	edi, 100
	je	.L24
	jg	.L23
	mov	eax, 100
	cmp	edi, 1
	je	.L21
	cmp	edi, 10
	mov	edx, 200
	mov	eax, -1
	cmove	eax, edx        # 相等就选 200
	ret
```

## 4. 🧠 内存视角

| 东西 | 存储区 | 说明 |
|---|---|---|
| 函数代码（分支/循环指令） | `.text` | 只读、可执行 |
| 循环变量、局部变量 | 栈 | 每次调用重新分配 |
| 跳转表 `CSWTCH.5` | `.rodata` | 只读数组（这里是 6 个 `int`） |
| 字符串字面量（格式串） | `.rodata` | 只读 |

控制流本身**不额外占内存**；跳转表是编译器生成的静态数据，放在只读段。

## 5. 优化器的“魔法”

`while_count`（数 n 的二进制位数）在 `-O2` 下被识别成“最高位位置 + 1”：

```asm
while_count:
	test	edi, edi
	je	.L17
	bsr	edi, edi        # 位扫描：找到最高位的 1 的位置
	lea	eax, 1[rdi]
	ret
```

`bsr`（bit scan reverse）一步替代了整个循环。这说明：**你写的控制流不一定按字面执行**。

## 6. 编译与观察

```bash
cd study/L14_control
make            # control.out
make run        # 运行
make asm_O0     # -O0 汇编 control_O0.s
make asm_O2     # -O2 汇编 control_O2.s
make inspect    # 打印运行 + 关键函数汇编
```

## 7. 真实输出（本机实测）

```text
classify(-5,0,7) = -1 0 1
sum_to(10)        = 55
while_count(255)  = 8
switch_dense(-1)  = -1
switch_dense(0)   = 10
switch_dense(1)   = 99
switch_dense(2)   = 5
switch_dense(3)   = 77
switch_dense(4)   = 33
switch_dense(5)   = 1
switch_dense(6)   = -1
switch_sparse(1)    = 100
switch_sparse(10)   = 200
switch_sparse(100)  = 300
switch_sparse(1000) = 400
switch_sparse(7)    = -1
```

## 8. 常见坑

- **`switch` 忘记 `break`**：会**贯穿（fallthrough）**到下一个 case。
- **`case` 只能是整型常量表达式**，不能是变量（C 不支持运行时 case）。
- **`switch` 的 `default` 不写**：未匹配时什么都不做，容易漏逻辑。
- **`=` 与 `==`**：`if (x = 0)` 是赋值（结果为 0，永远走 else），且常有警告。
- **有符号循环变量溢出**：`for (int i = 0; i <= INT_MAX; i++)` 是 UB（i++ 溢出）。
- **在 `case` 里定义变量**：需要加花括号作用域，否则可能编译错误。
- **依赖 UB 的循环**：优化器可能直接删掉整个循环，别写越界/溢出的循环条件。

## 9. 练习（答案在 `answer/`）

1. 在 `switch_dense` 里加一个 `case 6: return 42;`（范围变成 0..6），重新看 `-O2` 是否仍用跳转表。
2. 写一个**故意贯穿**的 switch（例如根据月份累加天数），说明 `break` 的作用。
3. 对比 `while_count` 在 `-O0` 与 `-O2` 的汇编，解释 `bsr` 为什么能替代循环。

<details>
<summary>参考答案</summary>

1. 仍是跳转表：范围 0..6 连续，GCC 会用 7 项的 `CSWTCH.x` 表，索引 `x`。
2. 例如 `case 3: days += 31; /* fallthrough */ case 4: ...`，不写 `break` 就会继续执行下一个 case；
   这正是「月份累加天数」常用的技巧，但要加注释说明是有意为之。
3. `-O0` 用 `shr` + `add` + `cmp/jne` 循环；`-O2` 用 `bsr edi,edi` 得到最高位位置，
   再加 1 就是二进制位数（`255 -> 7+1 = 8`），无需循环。

</details>

## 10. 小结

- `if` = `cmp` + 条件跳转；循环 = 初始化 + 条件 + 跳回。
- 密集 `switch` 常用**跳转表**（`.rodata` 里的数组）；稀疏 `switch` 用比较链/比较树。
- 优化器会把简单逻辑换成 `cmove`、`bsr` 等，C 代码不等于最终指令。
- 下一课 L15：函数调用时参数和返回值怎么传。

## 🍎🧩 跨平台差异

- 跳转表的实现、是否使用，取决于编译器与优化等级；ARM 上常见 `br` 跳转表。
- 分支预测/`cmove` 属于 CPU 相关优化，不同架构指令不同。
- `case` 的整数提升规则跨平台一致；但 `int` 宽度不同会影响可达范围。
