# L05 练习参考答案

## 练习 1：初值改成非零

把 `math_utils.c` 改成：

```c
int math_calls = 1;   /* 非零初值 -> 进 .data，符号 D */
```

重新编译后 `nm math_utils.o`（本机实测）：

```text
0000000000000000 T add
0000000000000000 D math_calls
0000000000000027 T mul
```

`math_calls` 从 `B`（`.bss`）变成了 `D`（`.data`）。运行输出会变成：

```text
x=5 y=20 calls=3
```

因为初值是 1，`add` 和 `mul` 各加 1，最终为 3。

## 练习 2：把库放到 main.o 前面

```bash
gcc -L. -lmathutils main.o -o wrong.out
```

报错（本机实测）：

```text
/usr/bin/ld: main.o: in function `main':
main.c:20:(.text+0x17): undefined reference to `add'
main.c:21:(.text+0x29): undefined reference to `mul'
main.c:24:(.text+0x32): undefined reference to `math_calls'
collect2: error: ld returned 1 exit status
```

**原因**：GNU ld 从左到右扫描输入。先遇到 `-lmathutils` 时，还没有任何「未定义符号」的请求，
所以库里的 `math_utils.o` 不会被拉进来；等后面遇到 `main.o` 产生了 `U add/mul/math_calls`，
库已经扫过、不会再回头，于是报未定义引用。

**正确顺序**（引用方在前）：

```bash
gcc main.o -L. -lmathutils -o app_lib.out
```

## 练习 3：重复定义

新增 `dup.c`：

```c
int math_calls = 0;
```

然后：

```bash
gcc -c dup.c -o dup.o
gcc main.o math_utils.o dup.o -o dup.out
```

报错（本机实测）：

```text
/usr/bin/ld: dup.o:(.bss+0x0): multiple definition of `math_calls';
math_utils.o:.../math_utils.c:17: first defined here
collect2: error: ld returned 1 exit status
```

一个全局符号只能有**一个**定义（`extern` 声明可以有很多个，定义只能一个）。
头文件里因此只放 `extern int math_calls;` 这样的声明，把定义留在某个 `.c` 中。
