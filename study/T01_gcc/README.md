# T01 · gcc 常用选项

## 学习目标

- 熟悉 `-O/-g/-Wall/-Wextra/-Werror/-std/-D/-I/-M/-MM/-fPIC/-shared` 等常用选项。
- 会用 `-D` 在编译期改变宏，用 `-MM` 生成依赖。
- 知道 `-Wall` 与 `-Werror` 的关系，以及调试版/发布版的差异。

## 1. 常用选项速查

| 选项 | 作用 |
|---|---|
| `-std=c11` | 选择 C 标准 |
| `-O0/-O1/-O2/-O3` | 优化等级（越大越快，越难调试） |
| `-g` | 生成调试信息（gdb 用） |
| `-Wall -Wextra` | 打开常用警告 |
| `-Werror` | 把警告当错误（CI 常用） |
| `-DNAME=VALUE` | 定义宏 |
| `-Iinclude` | 追加头文件搜索路径 |
| `-M` / `-MM` | 生成依赖（`-MM` 不含系统头） |
| `-fPIC -shared` | 生成共享库 |
| `-c` | 只编译/汇编，不链接 |
| `-E` / `-S` | 只预处理 / 只生成汇编 |

## 2. 调试版 vs 发布版 vs 改宏

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g -O0 gcc_demo.c -o debug.out
gcc -std=c11 -O2 -DNDEBUG gcc_demo.c -o release.out
gcc -std=c11 -g -O0 -DVALUE=99 gcc_demo.c -o value.out
```

实测：

```text
== -O0 ==
VALUE=10 square(3)=9
== -DVALUE=99 ==
VALUE=99 square(3)=9
== -O2 ==
VALUE=10 square(3)=9
```

- `-D` 在预处理阶段就替换了 `VALUE`。
- `-O2` 不改变结果，但会重排/内联/常量折叠（L03）。

## 3. 依赖生成：`-M` vs `-MM`

```text
== gcc -MM ==
gcc_demo.o: gcc_demo.c

== gcc -M（会包含系统头）==
gcc_demo.o: gcc_demo.c /usr/include/stdc-predef.h /usr/include/stdio.h \
 /usr/include/x86_64-linux-gnu/bits/libc-header-start.h ...
```

- `-MM` 只列用户头文件，适合写进 Makefile。
- `-M` 连系统头也列出来，通常太长。

## 4. 警告与 `-Werror`

`-Wall` 对未使用变量报警：

```text
warn.c:6:9: warning: unused variable 'unused' [-Wunused-variable]
```

加 `-Werror` 后变成错误，编译失败：

```text
warn.c:6:9: error: unused variable 'unused' [-Werror=unused-variable]
cc1: all warnings being treated as errors
```

所以工程里常用 `-Wall -Wextra -Werror`，让问题在 CI 阶段就暴露。

## 5. 生成共享库

```bash
gcc -fPIC -shared gcc_demo.c -o libdemo.so
file libdemo.so
# ELF 64-bit LSB shared object, x86-64, ...
```

- `-fPIC`：位置无关代码；
- `-shared`：生成共享库（L06）。

## 6. 编译与观察

```bash
cd study/T01_gcc
make            # debug.out
make run        # 三种版本
make deps       # -MM / -M
make warnings   # -Wall 报警
make werror     # -Werror 变错误（预期失败）
make pic        # 生成 .so
make inspect    # 运行 + 依赖 + 警告 + file/size
```

## 7. 常见坑

- **以为 `-O2` 一定更快**：对小函数可能内联过度，代码膨胀；要测量。
- **`-g` 与 `-O2` 一起用**：可以，但优化后变量可能被优化掉，调试体验变差。
- **`-Wall` 不是“所有警告”**：还有 `-Wextra`、`-Wpedantic`、`-Wconversion` 等。
- **`-D` 宏没有类型**：`-DVALUE=abc` 会把 `VALUE` 替换成标识符 `abc`，可能编译失败。
- **`-MM` 的输出要写进 Makefile**：配合 `-include` 自动依赖（T02）。

## 8. 练习（答案在 `answer/`）

1. 用 `-DVALUE=7` 编译并运行，确认输出变化。
2. 比较 `gcc -M` 与 `gcc -MM` 的输出行数，解释差异。
3. 修复 `warn.c` 的未使用变量，使 `-Wall -Wextra -Werror` 编译通过。

<details>
<summary>参考答案</summary>

1. 输出 `VALUE=7 square(3)=9`。
2. `-MM` 只有一行（用户源文件）；`-M` 还会列出 `/usr/include` 下的系统头，行数多很多。
3. 删掉 `unused`，或用 `(void)unused;` 显式表示“有意不用”。

</details>

## 9. 小结

- `-O` 控制优化，`-g` 生成调试信息，`-std` 选标准。
- `-Wall -Wextra -Werror` 是工程常用的警告组合。
- `-D` 定义宏，`-I` 加头文件路径，`-M/-MM` 生成依赖。
- `-fPIC -shared` 生成共享库。
- 下一课 T02：用 Make 管理多文件工程。

## 🍎🧩 跨平台差异

- Windows MSVC：用 `/O2`、`/Zi`、`/W4`、`/D`、`/I`、`cl` 而非 gcc。
- macOS：`gcc` 实际是 clang，选项基本兼容；`-shared` 用 `-dynamiclib`。
- `-march=native` 等选项依赖 CPU，跨机器分发别用。
