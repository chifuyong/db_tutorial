# T02 · Make 工程化

## 学习目标

- 会写多文件工程的 Makefile：变量、模式规则、自动变量。
- 用 `-MMD -MP` + `-include` 实现**自动依赖**（改头文件自动重编）。
- 用条件变量在 `debug/release` 间切换。
- 知道 `$@ / $< / $^` 的含义，会用 `make -n`/`-j`。

## 1. 为什么需要 Make

多文件工程里，如果每次都 `gcc *.c`，改一个文件就全量重编，慢且没必要。
Make 根据**时间戳**只重建“变了的目标”，并自动处理依赖关系。

```mermaid
flowchart LR
    C["calc.c"] --> O1["calc.o"]
    U["util.c"] --> O2["util.o"]
    H["util.h"] --> O1
    H --> O2
    O1 --> B["calc 可执行"]
    O2 --> B
```

## 2. 本课 Makefile 要点

```make
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0
CFLAGS  += -MMD -MP

SRC     := calc.c util.c
OBJ     := $(SRC:.c=.o)
DEPS    := $(OBJ:.o=.d)
TARGET  := calc

$(TARGET): $(OBJ)
	$(CC) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEPS)
```

| 自动变量 | 含义 |
|---|---|
| `$@` | 目标名（如 `calc`、`util.o`） |
| `$<` | 第一个依赖（如 `util.c`） |
| `$^` | 所有依赖（去重） |

`$(SRC:.c=.o)` 把 `.c` 后缀替换成 `.o`，得到对象文件列表。

## 3. 自动依赖：`-MMD -MP`

编译时 `-MMD` 会额外生成 `util.d`：

```text
util.o: util.c util.h
util.h:
```

`-MP` 给每个头文件补一条空的 `util.h:` 规则，避免删掉头文件后 make 报错。
`-include $(DEPS)`（前面有 `-`）表示“依赖文件不存在也不报错”（第一次构建时还没有）。

这样改了 `util.h`，`calc.o` 和 `util.o` 都会自动重编。

## 4. debug / release 切换

```make
MODE ?= debug
ifeq ($(MODE),release)
CFLAGS := -std=c11 -O2 -DNDEBUG -MMD -MP
endif
```

```bash
make              # debug
make MODE=release # release
make info         # 看当前变量
```

实测：

```text
MODE  = debug
CC    = gcc
CFLAGS= -std=c11 -Wall -Wextra -Wpedantic -g -O0 -MMD -MP

MODE  = release
CFLAGS= -std=c11 -O2 -DNDEBUG -MMD -MP
```

## 5. `make -n` 与 `make -j`

```text
$ make -n
gcc ... -c calc.c -o calc.o
gcc ... -c util.c -o util.o
gcc calc.o util.o -o calc
```

`-n` 只打印、不执行，用来检查命令；`-j2`/`-j$(nproc)` 并行构建多个目标。

## 6. 编译与观察

```bash
cd study/T02_make
make            # 构建
make run        # 运行
make info       # 打印变量
make MODE=release run
make -n         # 干跑
make -j2        # 并行
make clean
```

实测运行：

```text
add(2,3) = 5
mul(4,5) = 20
```

## 7. 常见坑

- **`CC ?= gcc` 不生效**：make 内置了 `CC=cc`，`?=` 看到它“已定义”就不会赋值。要默认 gcc 就写 `CC := gcc`。
- **TAB 不是空格**：recipe 行必须以 **Tab** 开头，否则报 `missing separator`。
- **自动变量只在 recipe 里有效**：`$@` 等不能用在普通变量赋值里。
- **依赖文件不存在**：`-include` 前的 `-` 就是为此。
- **忘记 `.PHONY`**：像 `clean`、`run` 这种不对应真实文件的目标应声明为 phony。
- **并行顺序问题**：`-j` 下目标要无副作用竞争；生成多个文件的规则要小心。

## 8. 练习（答案在 `answer/`）

1. 新增 `sub.c/sub.h` 并让 Makefile 自动把它编进工程（提示：改 `SRC`）。
2. 改一下 `util.h`（如加注释），执行 `make -n`，确认 `calc.o`/`util.o` 都会重编。
3. 解释 `$@`、`$<`、`$^` 在链接规则里分别是什么。

<details>
<summary>参考答案</summary>

1. `SRC := calc.c util.c sub.c`，并 include `sub.h`；其余规则不用改。
2. `util.h` 在 `.d` 依赖里，改它后 `make -n` 会显示重新编译两个 `.o`。
3. 链接规则 `$(TARGET): $(OBJ)` 里：`$@=calc`，`$<=calc.o`，`$^=calc.o util.o`。

</details>

## 9. 小结

- Make 根据时间戳做增量构建。
- 模式规则 + 自动变量让多文件工程更简洁。
- `-MMD -MP` + `-include` 自动维护头文件依赖。
- 条件变量切换 debug/release；`-n` 干跑、`-j` 并行。
- 下一课 T03：gdb 基础调试。

## 🍎🧩 跨平台差异

- GNU make 与 BSD make 语法有差异（如 `:=`、条件语法）。
- Windows 常用 `nmake`/MSBuild 或 MinGW 的 make。
- `nproc`（Linux）对应 macOS 的 `sysctl -n hw.ncpu`。
