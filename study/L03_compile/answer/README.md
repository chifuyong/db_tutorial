# L03 练习参考答案

## 练习 1：AT&T 与 Intel 的操作数顺序

同一句把 `x=3` 存到栈上：

```text
# AT&T（compile.s）
movl	$3, -12(%rbp)          # 源在前：立即数 $3 -> 目的 -12(%rbp)

# Intel（compile_intel.s）
mov	DWORD PTR -12[rbp], 3  # 目的在前：-12[rbp] <- 3
```

AT&T 特点：寄存器带 `%`、立即数带 `$`、源在左目的在右、宽度后缀 `movl/movq`。
Intel 特点：目的在左、源在右、用 `DWORD PTR` 之类的修饰。

## 练习 2：循环上界改成变量

```c
int n = 3;
for (int i = 0; i < n; i++)
    total += arr[i];
```

生成的数组寻址仍然是「基址 + 下标 × 4」：

```asm
mov	eax, DWORD PTR -8[rbp]        # i
cdqe
mov	eax, DWORD PTR -32[rbp+rax*4] # arr[i]
```

`*4` 来自 `sizeof(int)==4`，与上界是不是常量无关。变的只是循环条件改成和 `n` 比较。

## 练习 3：`-O2` 下 z / total 还在栈上吗

不在。`-O2` 能看到 `x=3,y=4` 是常量，于是：

- `add(3,4)` 直接算成 `7`；
- 循环 3 次累加 `10+20+30` 直接算成 `60`；
- 最终只剩两条把常量送进参数寄存器的指令：

```asm
mov	ecx, 60     # total
mov	edx, 7      # z
```

这叫**常量折叠（constant folding）**。栈上的 `x/y/z/arr/total/i` 全部被消除。
你可以用 `objdump -d compile.out`（编译时不要 `-O2`）对比看差异。
