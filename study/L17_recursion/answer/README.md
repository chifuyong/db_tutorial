# L17 练习参考答案

## 练习 1：估算递归层数

栈上限（本机）：`ulimit -s` 输出 `8192` KB = 8MB。
若每层约 `1KB`，则理论上限约：

```text
8 * 1024 KB / 1 KB ≈ 8192 层
```

实际每层还有返回地址（8 字节）、保存的 rbp、对齐填充等，所以真实上限更小。

用 `ulimit` 做实验：

```bash
bash -c 'ulimit -s 1024; ./stack_overflow.out'   # 1MB 栈，约千层内崩
```

## 练习 2：迭代版 factorial

```c
unsigned long long fact_iter(int n)
{
    unsigned long long r = 1;
    for (int i = 2; i <= n; i++) {
        r *= (unsigned long long)i;
    }
    return r;
}
```

`-O2` 汇编里只有循环跳转（`imul` + `cmp`/`jne`），没有 `call fact_iter`。
迭代不增加调用深度，栈占用是常数级。

## 练习 3：为什么 `sum_tail` 能变循环、`fact` 不能

- `sum_tail(n, acc)` 里，递归调用 `sum_tail(n-1, acc+n)` 是**最后一步**，
  返回后没有任何待办工作。编译器可以：
  1. 更新参数 `n = n - 1`、`acc = acc + n`；
  2. `jmp` 回函数开头，**复用当前栈帧**。
  这就是尾调用优化（TCO），最终变成循环。

- `fact(n)` 里，调用 `fact(n-1)` 返回后还要做 `n * (返回值)`，
  `n` 必须保留在当前帧里，不能提前释放，于是每层都得压栈，无法消除。

注意：C 标准不保证 TCO；`-O0` 下即使尾递归也照样压栈（本课的 `sum_tail` 在 `-O0` 也会 `call`）。
