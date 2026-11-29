# L14 练习参考答案

## 练习 1：加 `case 6` 后仍是跳转表

```c
case 6: return 42;
```

`-O2` 本机实测仍是跳转表（7 项，`CSWTCH.1`，大小 28 字节 = 7×4）：

```asm
switch_dense:
	mov	eax, -1
	cmp	edi, 6
	ja	.L1
	mov	edi, edi
	lea	rax, CSWTCH.1[rip]
	mov	eax, DWORD PTR [rax+rdi*4]
.L1:
	ret

	.type	CSWTCH.1, @object
	.size	CSWTCH.1, 28
CSWTCH.1:
	.long	10
	.long	99
	...
```

只要 case 值**连续且范围小**，跳转表就划算，优化器倾向用它。

## 练习 2：故意贯穿（fallthrough）

```c
int days_from_month(int m)
{
    int days = 0;
    switch (m) {
        case 12: days += 31;   /* fallthrough */
        case 11: days += 30;   /* fallthrough */
        case 10: days += 31;   /* fallthrough */
        case 9:  days += 30;   /* fallthrough */
        /* ...省略... */
        case 2:  days += 28;   /* fallthrough */
        case 1:  days += 31;   break;
        default: return -1;
    }
    return days;
}
```

不写 `break` 时，匹配到某个 case 后会**继续执行下面的 case**，所以从 `m` 一直累加到 1 月。
这是有意利用贯穿；现代编译器/静态检查会提示 `-Wimplicit-fallthrough`，应加注释或
`__attribute__((fallthrough));` 明确表示「故意贯穿」。

## 练习 3：`bsr` 为什么能替代循环

`while_count` 统计无符号整数 `n` 的二进制位数：

```c
while (n > 0) { n >>= 1; count++; }
```

`-O0`：`shr`（右移）+ `add` + `cmp/jne`，循环 `位数` 次。
`-O2`：

```asm
test	edi, edi
je	.L17
bsr	edi, edi       # 找到最高位 1 的位置（从 0 开始）
lea	eax, 1[rdi]    # 位数 = 最高位位置 + 1
ret
```

`bsr`（Bit Scan Reverse）一条指令就得到最高位位置，例如 `255 = 0b11111111`，
最高位在位置 7，所以位数 = 8。整个循环被折叠成 O(1) 指令。
