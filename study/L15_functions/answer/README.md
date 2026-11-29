# L15 练习参考答案

## 练习 1：`add9` 的第 7/8/9 个参数

```c
int add9(int a, int b, int c, int d, int e, int f,
         int g, int h, int i)
{
    return a + b + c + d + e + f + g + h + i;
}
```

`gcc -O0 -S -masm=intel` 生成后，三个「超编」参数分别在：

```asm
mov	eax, DWORD PTR 16[rbp]   # g（第 7 个）
mov	eax, DWORD PTR 24[rbp]   # h（第 8 个）
mov	eax, DWORD PTR 32[rbp]   # i（第 9 个）
```

规律：`[rbp+8]` 是返回地址，往上是调用者压入的参数，第 7 个从 `+16` 开始，
之后每个 +8（`int` 是 4 字节，但受对齐/调用者布局影响，本机按 8 字节槽位排）。

## 练习 2：`swap` 通过指针交换

```c
void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

int main(void)
{
    int x = 1, y = 2;
    swap(&x, &y);
    printf("x=%d y=%d\n", x, y);   /* x=2 y=1 */
    return 0;
}
```

`swap` 的参数 `a`、`b` 分别在 `rdi`、`rsi`，它们是 `x`、`y` 的**地址**。
函数里 `*a`、`*b` 读写的就是 `main` 栈帧里的 `x`、`y`，所以交换生效。

## 练习 3：`-O2` 下 `add` 变成 `lea`

```asm
add:
	endbr64
	lea	eax, [rdi+rsi]
	ret
```

`rdi`、`rsi` 已经是两个参数，`lea eax, [rdi+rsi]` 直接算 `rdi + rsi` 放进 `eax`。
一条指令同时完成「读两个寄存器 + 相加 + 写结果」，无需栈、无需 `mov`/`add` 两条指令。
