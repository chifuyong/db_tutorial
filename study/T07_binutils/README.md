# T07 · binutils 与 ELF 实战

## 学习目标

- 会用 `file / size / readelf / nm / objdump / strings / ar / addr2line`。
- 看懂 ELF 的 **节区 / 符号 / 反汇编** 输出。
- 知道「可重定位文件 / 可执行文件 / 静态库」的形态差异。

## 前置知识

- L04 节区；L05 链接；L06 动态链接。

## 1. 工具速查

| 工具 | 看什么 |
|---|---|
| `file` | 文件类型（ELF 可执行/可重定位/共享库/归档） |
| `size` | `.text/.data/.bss` 大小 |
| `readelf -h/-S/-s/-r/-d` | ELF 头 / 节区 / 符号 / 重定位 / 动态段 |
| `nm` | 符号表（`T/D/B/R/U`，小写=本地） |
| `objdump -d/-h/-s` | 反汇编 / 节头 / 节内容 |
| `strings` | 文件里的可打印字符串 |
| `ar t/rcs/x` | 静态库成员 / 打包 / 解包 |
| `addr2line` | 地址 → `文件:行` |

## 2. 三种 ELF

```text
elfdemo.o    : ELF 64-bit LSB relocatable, x86-64 ...     # 目标文件
elfdemo.out  : ELF 64-bit LSB pie executable, x86-64 ...  # 可执行文件
libelfdemo.a : current ar archive                          # 静态库（.o 的归档）
```

`file` 一眼就能区分。`relocatable` 的节地址通常为 0，`executable` 才有最终地址。

## 3. 节区与符号（本机实测）

`readelf -S`（节选）：

```text
[16] .text      PROGBITS  0x1060  ...
[18] .rodata    PROGBITS  0x2000  ...
[25] .data      PROGBITS  0x4000  ...
[26] .bss       NOBITS    0x4020  ...
[34] .symtab    SYMTAB    ...
[35] .strtab    STRTAB    ...
```

`nm`（节选）：

```text
0000000000004010 D g_init     # 已初始化全局
0000000000004018 D g_msg      # 指针（已初始化）
0000000000004024 B g_zero     # 未初始化（.bss）
0000000000001149 t helper     # static 函数（本地）
000000000000115b T main       # 全局函数
                 U printf     # 未定义，运行时由 libc 提供
```

- 大写 `T/D/B/R`：全局符号；
- 小写 `t/d/b/r`：本地（`static`）符号；
- `U`：未定义（要靠链接/动态库解决）。

## 4. 反汇编 `main`

```text
000000000000115b <main>:
    115b: endbr64
    115f: push   %rbp
    1160: mov    %rsp,%rbp
    1168: mov    0x2ea9(%rip),%rbx   # 4018 <g_msg>
    116f: mov    0x2e9b(%rip),%eax   # 4010 <g_init>
    1177: call   1149 <helper>
    1190: call   1050 <printf@plt>
```

`objdump` 会把地址和符号对应起来，便于把汇编和 C 变量对上号。

## 5. 其它工具

```text
$ strings elfdemo.out | grep -i binutils
hello binutils           # .rodata 里的字面量
...

$ ar t libelfdemo.a
elfdemo.o                # 归档里只有一个成员

$ addr2line -e elfdemo.out -f -C 0x115b
main
.../elfdemo.c:14         # 地址翻译回源码
```

## 6. 🧠 文件偏移 vs 虚拟地址

| 视角 | 例子 | 说明 |
|---|---|---|
| 文件偏移 | `.text` 在文件 0x1060 | 磁盘上的位置 |
| 虚拟地址 | `.text` 在 0x1060（VMA） | 加载后的地址 |
| `.bss` | NOBITS，文件偏移与后一节相同 | 不占文件，运行时清零 |

> 本程序是 PIE，运行时实际地址会被随机化；`readelf/objdump` 展示的是“链接时的相对布局”。

## 7. 编译与观察

```bash
cd study/T07_binutils
make            # .o / .out / .a
make run
make inspect    # 一次跑完所有工具
```

## 8. 真实运行输出

```text
$ ./elfdemo.out
84 hello binutils
```

## 9. 常见坑

- **把 `nm` 的 `T` 当成“一定可执行”**：它只是符号类型（text），权限还要看段。
- **程序被 strip**：符号没了，`nm` 只能看到动态符号，`bt`/`addr2line` 也受限。
- **`ar` 不是链接器**：它只是打包 `.o`；链接仍由 `ld`/`gcc` 完成。
- **`size` 的 data 列**：不同版本对 rodata/relro 的归类可能不同，结合 `objdump -h` 看。
- **PIE 地址**：`nm` 的地址是相对基址，运行时还要加 ASLR 基址。
- **`strings` 会匹配路径**：本机输出里还出现了包含 “binutils” 的目录名，注意过滤。

## 10. 练习（答案在 `answer/`）

1. 用 `nm` 找出本程序里的 `U` 符号，并说明它们由谁提供。
2. 用 `readelf -S` 证明 `.bss` 是 `NOBITS`，并解释它为什么不占文件。
3. 用 `ar x` 解包 `libelfdemo.a`，再用 `nm` 查看里面的符号。

<details>
<summary>参考答案</summary>

1. `U printf` 等，由 libc（动态库）在运行时提供。
2. `.bss` Type=NOBITS，文件偏移与下一节相同，说明没有文件内容；加载时清零。
3. `ar x libelfdemo.a` 得到 `elfdemo.o`，`nm elfdemo.o` 能看到 `T main`/`t helper` 等。

</details>

## 11. 小结

- binutils 是“看 ELF”的瑞士军刀：`file/size/readelf/nm/objdump/strings/ar/addr2line`。
- ELF 有可重定位/可执行/共享库等类型；节区与符号是分析的核心。
- `nm` 的大小写、`readelf -S` 的 NOBITS、`addr2line` 的地址翻译要熟练。
- 下一课 T08：运行时观察与性能（ldd/strace/perf/gprof/gcov）。

## 🍎🧩 跨平台差异

- macOS：ELF 工具换成 `otool`/`nm`/`size`/`ar`，格式是 Mach-O。
- Windows：`dumpbin`/`lib.exe`，格式是 PE/COFF。
- 符号修饰（name mangling）主要涉及 C++；C 符号一般就是函数名（可能加下划线前缀）。
