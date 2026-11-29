# L27 · 文件 IO：文本与二进制

## 学习目标

- 掌握 `fopen/fclose`、`fprintf/fgets`、`fwrite/fread`、`fseek/ftell`。
- 分清**文本模式**与**二进制模式**。
- 学会检查返回值、用 `perror` 报错。
- 理解“直接把结构体写文件”为什么**不可移植**（padding + 字节序），为 L29 铺垫。

## 前置知识

- L11 字符串；L22 结构体 padding；L09 字节序。

## 1. 基本流程

```mermaid
flowchart LR
    A["fopen(path, mode)"] --> B{"成功?"}
    B -- no --> E["perror 并处理错误"]
    B -- yes --> C["fprintf/fgets 或 fwrite/fread"]
    C --> D["fclose(f)"]
```

`fopen` 的常用模式：

| 模式 | 含义 |
|---|---|
| `"r"` | 读文本（不存在则失败） |
| `"w"` | 写文本（存在则截断） |
| `"a"` | 追加 |
| `"rb"` / `"wb"` | 读/写二进制 |

## 2. 文本 IO

```c
FILE *f = fopen("demo.txt", "w");
fprintf(f, "line1: hello\n");
fclose(f);
```

读：

```c
char line[128];
while (fgets(line, sizeof line, f) != NULL) {
    printf("%s", line);   /* line 里已含 '\n' */
}
```

实测文本内容（`xxd`）：

```text
00000000: 6c69 6e65 313a 2068 656c 6c6f 0a6c 696e  line1: hello.lin
00000010: 6532 3a20 3432 0a                        e2: 42.
```

## 3. 二进制 IO 与文件大小

```c
fwrite(recs, sizeof(Record), 3, f);   /* 3 条记录 */
fread(in, sizeof(Record), 3, f);
```

求文件大小：

```c
fseek(f, 0, SEEK_END);   /* 移到末尾 */
long size = ftell(f);    /* 当前偏移 = 大小 */
rewind(f);               /* 回到开头 */
```

实测：`sizeof(Record)=32`，3 条记录 = 96 字节，与 `ftell` 一致。

## 4. 直接把结构体写文件的问题

`Record` 的布局：

```mermaid
block-beta
  columns 1
  id["偏移 0：id（4 字节）"]
  name["偏移 4：name[16]（16 字节）"]
  pad["偏移 20：padding（4 字节，值是垃圾！）"]
  score["偏移 24：score（double，8 字节）"]
  id --> name --> pad --> score
```

实测 `demo.bin`：

```text
00000000: 0100 0000 616c 6963 6500 0000 0000 0000  ....alice.......
00000010: 0000 0000 ffff ffff 0000 0000 00e0 5640  ..............V@
```

注意偏移 `0x14..0x17` 的 `ffff ffff`——这是 **padding 的垃圾值**，也被写进了文件。
换个编译器/优化等级/运行环境，padding 可能不同，文件就不可复现。

再叠加**字节序**（double/int 的字节顺序），直接把结构体写文件只能“自己读自己”，
不能作为跨平台格式。**正确做法：逐字段序列化**（L29 mini-db 会做）。

## 5. 🧠 内存视角：文件 vs 缓冲区

| 东西 | 位置 | 说明 |
|---|---|---|
| `FILE` 对象 | libc 管理（堆/静态区） | 不透明结构，含缓冲区、fd、位置 |
| `FILE *` | 栈 | 指向 `FILE` 的指针 |
| 文件数据 | 磁盘 | `fwrite` 先写 libc 缓冲区，`fflush/fclose` 才落盘 |
| 读到的 `Record in[3]` | 栈 | 从缓冲区拷进来的副本 |

`fclose` 会 `fflush` 并释放资源；不 `fclose` 可能丢数据或泄漏 fd。

## 6. 编译与观察

```bash
cd study/L27_fileio
make
make run
make inspect    # 运行 + xxd 文本/二进制
```

## 7. 真实输出（本机实测）

```text
TEXT> line1: hello
TEXT> line2: 42
文本文件大小 = 23 字节

sizeof(Record) = 32
写入记录数 = 3
二进制文件大小 = 96 字节, 记录数 = 3
读入记录数 = 3
REC> id=1  name=alice  score=91.5
REC> id=2  name=bob    score=82.0
REC> id=3  name=carol  score=77.5
```

## 8. 常见坑

- **不检查 `fopen`**：文件打不开还继续用 `FILE*`，崩溃。
- **不检查 `fread/fwrite` 返回值**：短读/短写要处理（`fread < n` 可能遇到 EOF/错误）。
- **忘记 `fclose`**：缓冲区可能没落盘、文件描述符泄漏。
- **文本/二进制混用**：Windows 文本模式会把 `\n` 转 `\r\n`，二进制数据会被破坏。
- **拿 `feof` 当循环条件**：应先判断读操作返回值，`feof` 在“读到末尾之后”才为真。
- **直接 fwrite 结构体**：padding、字节序、对齐都不可移植。
- **`fgets` 保留换行**：需要时自己去掉末尾 `\n`。

## 9. 练习（答案在 `answer/`）

1. 写一个程序统计文本文件的行数（用 `fgets`）。
2. 把 `Record` 改为“逐字段写”：先写 id，再写定长 name，再写 score；说明好处。
3. 解释 `demo.bin` 里 `ffff ffff` 是什么，为什么它不该出现在“格式稳定”的文件里。

<details>
<summary>参考答案</summary>

1. `while (fgets(...)) lines++;`，见 answer。
2. 逐字段写可以避免 padding、并显式指定字节序（如统一小端），文件可跨平台解析。
3. 那是结构体 padding（偏移 20..23）的未初始化内容；格式稳定要求不写入 padding，逐字段序列化。

</details>

## 10. 小结

- `fopen/fclose` 成对；检查返回值、用 `perror`。
- 文本用 `fprintf/fgets`，二进制用 `fwrite/fread`。
- `fseek/ftell` 可求大小、定位。
- 直接写结构体会带上 padding/字节序，不可移植。
- 下一课 L28：预处理进阶（宏技巧、X-macro）。

## 🍎🧩 跨平台差异

- **文本换行**：Windows 文本模式 `\n` ↔ `\r\n`；二进制模式不转换。
- **路径分隔符**：Windows `\`，Unix `/`；路径大小写敏感性不同。
- **结构体二进制格式**：对齐/字节序/类型宽度都可能不同，跨平台请用明确序列化格式（如固定小端字段）。
