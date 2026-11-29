# L03 · 编译：`.i → .s`（C 语句变成汇编）

## 学习目标

- 会用 `gcc -S` 生成汇编，能选 AT&T / Intel 语法。
- 能在汇编里认出：**寄存器传参、栈上局部变量、数组寻址、循环跳转、函数调用**。
- 对比 `-O0` 与 `-O2`，理解「优化会重排甚至消除代码」。

## 前置知识

- L01/L02：知道四阶段与预处理。
- 一点点 x86-64 常识即可（本课会讲）。

## 1. 概念：编译阶段做什么

```mermaid
flowchart LR
    A[".i 预处理后的 C"] --> B["词法/语法分析"]
    B --> C["生成中间表示 IR"]
    C --> D["优化<br/>(可选, -O2)"]
    D --> E[".s 汇编文本"]
```

编译阶段**仍然不分配内存**，它只是把 C 语义翻译成「针对某个 CPU 的指令序列」。
真正的地址和存储布局要等「汇编 + 链接」之后才确定（L04/L05）。

### x86-64 System V 调用约定（本课会反复看到）

| 用途 | 寄存器 |
|---|---|
| 第 1~6 个整型/指针参数 | `rdi, rsi, rdx, rcx, r8, r9` |
| 返回值 | `rax` |
| 栈顶指针 | `rsp` |
| 帧指针（常用） | `rbp` |

## 2. 代码

`compile.c` 包含函数调用、局部变量、数组、循环（完整注释见文件）：

```c
int add(int a, int b)
{
    int sum = a + b;
    return sum;
}

int main(void)
{
    int x = 3, y = 4;
    int z = add(x, y);
    int arr[3] = {10, 20, 30};
    int total = 0;
    for (int i = 0; i < 3; i++)
        total += arr[i];
    printf("z=%d total=%d\n", z, total);
    return 0;
}
```

## 3. 🧠 内存视角：局部变量都落在栈帧里

`-O0` 下，`main` 先 `push rbp; mov rbp,rsp; sub rsp,32` 开出一块栈空间。
实测各变量相对 `rbp` 的位置（负偏移 = 栈上）：

```mermaid
block-beta
  columns 1
  ret["rbp+8：返回地址"]
  saved["rbp+0：保存的旧 rbp"]
  total["rbp-4：total"]
  i["rbp-8：i"]
  x["rbp-12：x = 3"]
  y["rbp-16：y = 4"]
  z["rbp-20：z = add(x,y)"]
  arr2["rbp-24：arr[2] = 30"]
  arr1["rbp-28：arr[1] = 20"]
  arr0["rbp-32：arr[0] = 10"]
  ret --> saved --> total --> i --> x --> y --> z --> arr2 --> arr1 --> arr0
```

要点：

- **局部变量在栈上**，地址随函数调用而生、随返回而「失效」。
- **数组在栈上连续存放**，`arr[i]` 的地址 = 基址 + `i * sizeof(int)`（这里是 `i*4`）。
- 字符串 `"z=%d total=%d\n"` 在 `.rodata`，不在栈上。
- 指令本身在 `.text`。

## 4. 编译与观察

```bash
cd study/L03_compile

make            # 生成 compile.out
make asm        # AT&T 语法 -> compile.s
make asm_intel  # Intel 语法 -> compile_intel.s
make asm_O2     # -O2 优化版 -> compile_O2.s
make run        # 运行
make inspect    # 打印运行结果 + -O0/-O2 的 add 与 main 汇编
```

## 5. 真实输出（本机实测）

运行：

```text
$ ./compile.out
z=7 total=60
```

### `-O0` 的 `add`（Intel 语法，省略 `.loc/.cfi` 行）

```asm
add:
	endbr64
	push	rbp
	mov	rbp, rsp
	mov	DWORD PTR -20[rbp], edi     # 参数 a 存到栈上 rbp-20
	mov	DWORD PTR -24[rbp], esi     # 参数 b 存到栈上 rbp-24
	mov	edx, DWORD PTR -20[rbp]     # 读 a
	mov	eax, DWORD PTR -24[rbp]     # 读 b
	add	eax, edx                    # eax = a + b
	mov	DWORD PTR -4[rbp], eax      # sum 存到 rbp-4
	mov	eax, DWORD PTR -4[rbp]      # 返回值放 eax
	pop	rbp
	ret
```

- 参数本来在 `edi/esi`，`-O0` 会先「落地」到栈上，再从栈读出来算。
- `sum` 在 `rbp-4`。返回值放 `eax`。

### `-O0` 的 `main`（节选）

```asm
main:
	push	rbp
	mov	rbp, rsp
	sub	rsp, 32                     # 开 32 字节栈帧
	mov	DWORD PTR -12[rbp], 3       # x
	mov	DWORD PTR -16[rbp], 4       # y
	mov	edx, DWORD PTR -16[rbp]     # 第 2 个参数 y -> esi
	mov	eax, DWORD PTR -12[rbp]
	mov	esi, edx
	mov	edi, eax                    # 第 1 个参数 x -> edi
	call	add                         # 调用 add
	mov	DWORD PTR -20[rbp], eax     # 返回值 -> z

	mov	DWORD PTR -32[rbp], 10      # arr[0]
	mov	DWORD PTR -28[rbp], 20      # arr[1]
	mov	DWORD PTR -24[rbp], 30      # arr[2]

	mov	DWORD PTR -4[rbp], 0        # total = 0
	mov	DWORD PTR -8[rbp], 0        # i = 0
	jmp	.L4
.L5:
	mov	eax, DWORD PTR -8[rbp]      # eax = i
	cdqe                                # 32 位 -> 64 位
	mov	eax, DWORD PTR -32[rbp+rax*4] # arr[i]：基址 + i*4
	add	DWORD PTR -4[rbp], eax      # total += arr[i]
	add	DWORD PTR -8[rbp], 1        # i++
.L4:
	cmp	DWORD PTR -8[rbp], 2        # i <= 2 ?
	jle	.L5

	mov	edx, DWORD PTR -4[rbp]      # 第 3 个可变参数 total
	mov	eax, DWORD PTR -20[rbp]
	mov	esi, eax                    # 第 2 个参数 z
	lea	rax, .LC0[rip]              # 第 1 个参数：格式串地址(.rodata)
	mov	rdi, rax
	mov	eax, 0                      # 可变参数函数要求 al=向量寄存器个数
	call	printf@PLT
```

三个关键点：

1. `call add` 前把参数塞进 `edi/esi`，返回后从 `eax` 取结果。
2. `-32[rbp+rax*4]` 就是**数组下标寻址**：`arr + i*4`。
3. `cmp ... ; jle .L5` 就是 **for 循环** 的比较 + 条件跳转。

### `-O2` 的同一段代码（被优化）

```asm
add:
	endbr64
	lea	eax, [rdi+rsi]      # 直接用 lea 做加法，连栈都不用
	ret

main:
	endbr64
	sub	rsp, 8
	mov	ecx, 60             # total=60 直接算好了
	mov	edx, 7              # z=7 直接算好了
	xor	eax, eax
	lea	rsi, .LC0[rip]
	mov	edi, 2
	call	__printf_chk@PLT
	xor	eax, eax
	add	rsp, 8
	ret
```

`-O2` 发现所有输入都是常量，直接**常量折叠**：`add` 被内联，循环被算成 `60`，
局部变量、循环、数组全都不见了。这就是「C 代码 ≠ 最终指令」。

## 6. 常见坑

- **不要依赖某次编译的栈偏移**：`rbp-4` 还是 `rbp-8` 由编译器决定，换个版本就变。
- **`-O0` 和 `-O2` 行为可能不同**：写未定义行为（如越界、有符号溢出）时，优化后可能「消失」或变样。
- **`volatile`**：告诉编译器「别把这个访问优化掉」，常用于硬件寄存器/信号。
- **AT&T 与 Intel 操作数顺序相反**：AT&T 是 `mov 源, 目的`，Intel 是 `mov 目的, 源`。

## 7. 练习（答案在 `answer/`）

1. 分别用 `make asm` 和 `make asm_intel` 生成两种语法，各找一条 `mov`，说明操作数顺序差异。
2. 把 `for (int i = 0; i < 3; i++)` 的 `3` 换成一个变量 `int n = 3;`，重新看汇编，数组寻址是否还是 `rax*4`？
3. 用 `-O2` 编译，找出 `z` 和 `total` 是否还存在于栈上，并解释原因。

<details>
<summary>参考答案</summary>

1. AT&T：`movl $3, -12(%rbp)`（源在前，寄存器带 `%`，立即数带 `$`）；
   Intel：`mov DWORD PTR -12[rbp], 3`（目的在前）。

2. 仍然是 `[rbp+rax*4]` 形式，因为 `sizeof(int)==4` 不变；变化的只是循环上界改成运行时比较。

3. `-O2` 下 `z=7`、`total=60` 都被常量折叠，直接作为 `mov edx,7` / `mov ecx,60` 传给 `printf`，
   **栈上不再有这两个变量**。因为编译器证明结果与运行无关，就把计算提前做完了。

</details>

## 8. 小结

- `gcc -S` 把 C 变成汇编；`-masm=intel` 换成 Intel 语法。
- x86-64 用 `rdi,rsi,...` 传参，`rax` 返回，局部变量在栈帧。
- 数组下标 = 基址 + 下标 × 元素大小（`[rbp+rax*4]`）。
- 循环 = 比较 + 条件跳转；优化会内联、折叠、消除代码。
- 下一课 L04：把 `.s` 汇编成 `.o`，看 ELF 的节区。

## 🍎🧩 跨平台差异

- **ARM64 (AArch64)**：参数用 `x0`–`x7`，返回 `x0`，帧指针 `x29`，栈指针 `sp`；数组寻址常见 `[x0, x1, lsl #2]`；没有 `rbp/rax`。
- **macOS x86-64**：同样是 System V ABI，寄存器约定一致，但符号加下划线（`_main`），汇编器/链接器不同。
- **Windows x64**：调用约定不同（前 4 个参数 `rcx,rdx,r8,r9`，还有影子空间），不能用 Linux 的寄存器结论套。
- 本课的「局部变量在栈、数组连续、循环是跳转」这些**结构性结论跨平台通用**。
