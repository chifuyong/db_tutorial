# C 语言底层学习教程

> 目标：**从底层往上**学 C —— 先把「编译 / 链接 / 内存」打通，再学语言特性；
> 每学一个概念，都回答同一个问题：**它在内存里长什么样、在哪里、活多久。**

本目录是独立自包含的，不影响仓库里原有的 `db_tutorial` 站点。

---

## 1. 适合谁

- 已经会一点编程（任意语言），想系统搞懂 **C + 编译链接 + 内存** 的人。
- 想弄明白「`int` 到底几个字节、放在哪」「函数调用时栈怎么长」「`malloc` 的堆和栈是什么关系」的人。
- 不满足于「能跑就行」，想用 `gcc / readelf / objdump / gdb` 亲手验证结论的人。

## 2. 环境与工具

本教程的所有实验在 **Ubuntu 24.04 x86-64 + GCC 13** 上实测，所需工具：

| 工具 | 用途 | 安装（Ubuntu） |
|---|---|---|
| `gcc` | 编译 / 汇编 / 链接 | `sudo apt install build-essential` |
| `make` | 构建 | 随 build-essential |
| `gdb` | 调试、看栈帧、看内存 | `sudo apt install gdb` |
| `readelf` `objdump` `nm` `size` `ldd` | 分析 ELF / 符号 / 反汇编 | `sudo apt install binutils` |

> 内存错误检测用 GCC 自带的 **AddressSanitizer**（`-fsanitize=address`），不依赖 valgrind。
> 所有输出均来自上述环境；**跨平台差异**（macOS / ARM64 / Windows）会在各课用 `🍎/🧩` 提示框单独说明，未实测的部分会明确标注。

## 3. 目录结构

```
study/
├── README.md              # 本文件：路线图与使用说明
├── Makefile               # 顶层构建：make / make Lxx / make inspect-Lxx
├── mermaid-check.md       # 图型自检（packet-beta / block-beta）
├── L01_hello/             # 每课一个目录
│   ├── README.md          #   课程正文（统一模板）
│   ├── *.c                #   全注释示例代码
│   ├── Makefile           #   本课构建
│   └── answer/            #   练习参考答案
├── L02_preprocess/
├── L03_compile/
├── L04_object/
├── L05_link/
├── L06_dynamic/
├── L07_multifile/
└── L08_memory_layout/
```

## 4. 怎么用

```bash
cd study

make list                    # 看有哪些课
make                         # 构建全部课程示例
make L03_compile             # 只构建某一课
make inspect-L04_object      # 打印该课的关键分析输出（反汇编/节区/重定位）
make clean                   # 清理
```

每节课都**先看 `README.md`，再读 `*.c`（注释是全的），最后自己跑 `make` 和 `make inspect-…` 对照**。
练习答案在各自目录的 `answer/` 下，**建议先自己写再看**。

## 5. 学习路线

**第 1 批 · 底层地基：编译链接 + 内存分区**

| 课 | 主题 | 你会亲手验证 |
|---|---|---|
| L01 | 环境与第一个程序、gcc 四阶段总览 | 源码如何变成 ELF；字符串字面量在 `.rodata` |
| L02 | 预处理 `.c → .i` | 宏展开、`#include` 展开、条件编译、头文件卫哨 |
| L03 | 编译 `.i → .s` | C 语句 → 汇编指令；`-O0/-O2` 差异 |
| L04 | 汇编 `.s → .o`、ELF 节区 | `.text/.rodata/.data/.bss` 如何成形 |
| L05 | 链接 `.o → 可执行` | 符号解析、重定位、静态库 |
| L06 | 动态链接 `.so` | `PLT/GOT`、`ldd`、依赖 |
| L07 | 多文件工程 | `static/extern`、声明 vs 定义、符号可见性 |
| L08 | 程序内存布局总览 | 五大区、栈向下/堆向上、`/proc/pid/maps` |

**第 2 批 · 数据类型 / 表达式 / 函数与栈**

| 课 | 主题 | 你会亲手验证 |
|---|---|---|
| L09 | 整数：sizeof/补码/字节序/溢出 | 小端、`-1=0xffffffff`、UBSan 抓有符号溢出 |
| L10 | 浮点：IEEE-754 | 符号/阶码/尾数位布局、`0.1+0.2`、inf/nan |
| L11 | 字符与字符串 | ASCII、UTF-8 多字节、NUL、`char[]` vs `char*` |
| L12 | 类型转换与对齐 | 截断、符号扩展、有符号/无符号坑、`_Alignof` |
| L13 | 位运算 | 掩码/置位/清位/翻转、算术右移、短路的区别 |
| L14 | 控制流与汇编 | `if`/循环/`switch` 跳转表 vs 比较链 |
| L15 | 函数与参数传递 | `rdi..r9`、第 7 个起上栈、返回值 `rax` |
| L16 | 栈帧与调用约定 | gdb 看返回地址/旧 rbp/局部变量、red zone |
| L17 | 递归与栈溢出 | `ulimit -s`、ASan `stack-overflow`、尾递归优化 |

**第 3 批 · 指针 / 结构体 / 堆 / 工程**

| 课 | 主题 | 你会亲手验证 |
|---|---|---|
| L18 | 指针本质与运算 | `&`/`*`、指针按类型缩放、NULL/`void*` |
| L19 | 指针与数组 | `a[i]==*(a+i)`、数组退化、`sizeof` 差异 |
| L20 | 多级指针/函数指针/const | `int**`、函数指针分发表、`const` 四种写法 |
| L21 | 二维数组 | 行优先连续、`int (*p)[3]` vs `int *q[3]` |
| L22 | 结构体布局 | padding、`offsetof`、成员重排、packed |
| L23 | union/enum/位域 | 共用存储、位域布局、原始位模式 |
| L24 | 存储类别 | auto/static/extern/register、作用域/生命周期/链接 |
| L25 | 动态内存 | malloc/realloc、chunk 头、ASan 抓 UAF/泄漏 |
| L26 | 内存调试 | gdb 条件断点 + ASan/UBSan 工作流 |
| L27 | 文件 IO | 文本/二进制、fseek/ftell、结构体直写的坑 |
| L28 | 预处理进阶 | X-macro、可变参数宏、`_Static_assert` |
| L29 | **mini-db 项目** | 多文件工程、行序列化、分页持久化、测试 |

**T 系列 · 工具链与调试专题**

| 课 | 主题 |
|---|---|
| T01 | gcc 常用选项（`-O/-g/-W/-D/-M/-fPIC/-shared`） |
| T02 | Make 工程化（模式规则、自动依赖、`-j`） |
| T03 | gdb 基础（断点/单步/finish/bt） |
| T04 | gdb 进阶（watch/条件断点/commands/display） |
| T05 | 崩溃现场（SIGSEGV、core、addr2line） |
| T06 | Sanitizer 与 `-fanalyzer` 静态分析 |
| T07 | binutils/ELF 实战（nm/objdump/readelf/ar） |
| T08 | 运行时与性能（ldd/strace/LD_PRELOAD/gprof/gcov/perf） |

> **全部 37 课已完成。** 学完这套课，你已经具备「懂底层、能调试、会工程化」的 C 能力，
> 但「精通」还需要真实项目（并发、网络、大型代码库、性能与安全）的长期实战。

## 5.1 从「熟练」到「精通」

- 把 L29 的 mini-db 继续做：加索引（B-tree）、WAL/事务、并发控制。
- 用 T 系列工具分析真实项目：`perf`、`strace`、Sanitizer、`-fanalyzer`。
- 读优秀 C 代码：SQLite、Redis、Linux 内核、musl libc。
- 补系统编程：进程/线程/信号/网络/文件系统。
- 做安全练习：缓冲区溢出、UAF、整数溢出、格式化字符串。

## 6. 每节课的统一模板

```
学习目标 → 前置知识 → 概念讲解（Mermaid 图）→ 全注释代码
→ 🧠 内存视角 → 编译/观察命令 → 真实运行输出
→ 常见坑 → 练习（answer/ 有答案）→ 小结 → 🍎/🧩 跨平台差异
```

其中 **🧠 内存视角** 是硬性要求，固定回答：**存储区、`sizeof` 大小、对齐、生命周期、地址增长方向**。

## 7. 图表约定

- **所有示意图用 Mermaid**，不用 ASCII 手绘。
- 字节 / 位布局用 **`packet-beta`**；地址空间 / 栈槽位用 **`block-beta`**；流程 / 指针关系用 `flowchart`；调用过程用 `sequenceDiagram`。
- 这两个 `-beta` 关键字新旧版本都识别，兼容性最好。
- `gcc/objdump/readelf/hexdump` 的**原始输出**用代码块原样展示（那是数据，不是示意图）。

## 8. 在博客（Jekyll 站点）里启用 Mermaid

本仓库是一个 Jekyll 站点。Jekyll / GitHub Pages **默认不渲染 Mermaid**，需要自己引入 `mermaid.js`。
在 `_layouts/default.html` 的 `</body>` 前加入（二选一，任选其一下载脚本 + 初始化）：

```html
<script src="https://cdn.jsdelivr.net/npm/mermaid@11/dist/mermaid.min.js"></script>
<script>
  // 把 ```mermaid 代码块（渲染成 <pre><code class="language-mermaid">）
  // 转成 <div class="mermaid">，交给 mermaid 渲染
  document.querySelectorAll('pre > code.language-mermaid').forEach(function (code) {
    var div = document.createElement('div');
    div.className = 'mermaid';
    div.textContent = code.textContent;
    code.parentNode.replaceWith(div);
  });
  mermaid.initialize({ startOnLoad: true });
</script>
```

> 说明：GitHub.com 直接预览 `.md` 时用的是它内置的（较旧）mermaid 版本，可能不认 `packet` 图；
> 以**本站点自引 mermaid.js** 渲染为准。先打开 `mermaid-check.md` 确认你的环境能出图。

## 9. 约定与说明

- 编译统一 `-std=c11 -Wall -Wextra -Wpedantic -g -O0`；涉及地址的演示加 `-fno-pie -no-pie` 让地址稳定、便于观察。
- 不对仓库原有文件做修改；本目录可单独拷贝出去使用。
