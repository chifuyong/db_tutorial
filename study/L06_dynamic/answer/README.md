# L06 练习参考答案

## 练习 1：用 `LD_LIBRARY_PATH` 运行 norpath 版本

```bash
LD_LIBRARY_PATH=. ./use_greet_norpath.out
```

本机实测输出：

```text
Hello, dynamic linking!
```

区别：

| 方式 | 何时生效 | 是否写进 ELF | 优先级 |
|---|---|---|---|
| `-Wl,-rpath,'$ORIGIN'` | 链接时写入 | ✅ 写进 `RUNPATH` | 中 |
| `LD_LIBRARY_PATH=.` | 运行时环境变量 | ❌ | 高 |

`rpath` 让程序「自带搜索路径」，部署后直接运行即可；`LD_LIBRARY_PATH` 临时指定，
适合调试或没有改链接参数时救急。

## 练习 2：只换 `.so`，不重新链接 exe

先备份，然后修改库源码里的问候语（把 `Hello,` 改成 `Hi,`），**只重新生成库**：

```bash
cp libgreet.c libgreet.c.bak
sed 's/Hello, /Hi, /' libgreet.c.bak > libgreet.c
make -B libgreet.so        # 只重建库，不重建 use_greet.out
./use_greet.out
```

本机实测输出变成：

```text
Hi, dynamic linking!
```

（实验后可 `mv libgreet.c.bak libgreet.c && make -B libgreet.so` 还原。）

**原因**：`greet` 的实现只在 `libgreet.so` 里；`use_greet.out` 里只有 `greet@plt` 和 GOT 表项。
每次启动，动态链接器都会加载当前的 `libgreet.so` 并把 `greet` 的真实地址填进 GOT。
只要函数签名（ABI）不变，就不需要重新链接使用它的程序。

> 注意：如果改了函数签名/结构体布局，就必须重新编译链接客户端，否则会 ABI 不兼容。

## 练习 3：为什么 `nm use_greet.out` 看不到 `greet` 的定义

```bash
nm use_greet.out | grep -i greet
```

本机实测：

```text
                 U greet
```

`U` = undefined。可执行文件里并没有 `greet` 的机器码，只有：

- `.plt.sec` 里的 `greet@plt` 跳板；
- `.got.plt` 里为 `greet` 预留的表项（`0x3fd0`）；
- `.rela.plt` 里类型为 `R_X86_64_JUMP_SLOT` 的重定位项。

真实地址由动态链接器在运行（本环境因 `BIND_NOW` 是在启动时）填进 GOT。
