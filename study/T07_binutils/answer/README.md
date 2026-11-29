# T07 练习参考答案

## 练习 1：找 `U` 符号

```bash
nm elfdemo.out | grep ' U '
```

本机输出类似：

```text
                 U printf@GLIBC_2.2.5
                 U __libc_start_main@GLIBC_2.34
```

这些是**未定义符号**，由动态库（libc / 启动代码）在运行时提供。
用 `ldd elfdemo.out` 可以看到依赖的 `libc.so.6`。

## 练习 2：证明 `.bss` 不占文件

```bash
readelf -S elfdemo.out | grep -A1 '\.bss'
```

本机输出：

```text
[26] .bss   NOBITS   0000000000004020  00003020
     0000000000000008  ...
```

- Type 是 `NOBITS`：文件里没有内容；
- 文件偏移 `0x3020` 与紧邻的节相同，说明没有为 `.bss` 分配文件空间；
- 加载时由内核把这一段清零。

## 练习 3：解包静态库

```bash
ar x libelfdemo.a      # 解出 elfdemo.o
nm elfdemo.o
```

能看到 `T main`、`t helper`、`D g_init`、`B g_zero` 等。
`ar t libelfdemo.a` 只列出成员名；`ar x` 才是解包。
