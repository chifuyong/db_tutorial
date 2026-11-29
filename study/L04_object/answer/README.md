# L04 练习参考答案

## 练习 1：`const` 数组 vs 普通数组

见 [`ex1.c`](./ex1.c)：

```c
const char A[] = "hi";   /* -> .rodata */
char B[] = "hi";         /* -> .data   */
int main(void) { return A[0] + B[0]; }
```

编译并观察：

```bash
gcc -std=c11 -O0 -c ex1.c -o ex1.o
nm -S ex1.o
objdump -h ex1.o
```

本机实测 `nm`：

```text
0000000000000000 0000000000000003 R A
0000000000000000 0000000000000003 D B
0000000000000000 000000000000001e T main
```

`objdump -h` 里：

```text
  1 .data         00000003 ...
  2 .bss          00000000 ...
  3 .rodata       00000003 ...
```

结论：`const char A[]` 是只读数据（`R`，`.rodata`）；`char B[]` 可写（`D`，`.data`）。

## 练习 2：`char g_buf[] = "hello";`

```c
char g_buf[] = "hello";   /* 数组，内容直接放在数组里 -> .data */
```

它是**数组而非指针**：`"hello"` 的 6 个字节（含 `\0`）被复制进 `g_buf` 自身的存储，
而 `g_buf` 本身可写，所以整块落在 `.data`。

对比 L04 主例子里的 `const char *g_str = "hello";`：
那是一个**指针变量**，指针里存的是「字符串在 .rodata 的地址」，这个地址要链接后才确定，
所以指针被放进 `.data.rel.local`（PIE 下可重定位数据节）。

## 练习 3：证明 `.bss` 不占文件

```bash
readelf -S ex1.o
```

输出里（节选）：

```text
  [ 2] .bss      NOBITS   0000000000000000  00000061
  [ 3] .rodata   PROGBITS 0000000000000000  00000061
```

- `.bss` 的 Type 是 `NOBITS`：文件里没有它的内容。
- `.bss` 的 `Offset`（`0x61`）与紧随其后的 `.rodata` 相同，说明文件在该位置**没有为 .bss 留字节**。

间接验证：把 `int big[1000000];` 这种未初始化全局加进去，`ls -l *.o` 文件大小几乎不变，
但 `size ex1.o` 的 `bss` 列会多出约 4,000,000 字节。
