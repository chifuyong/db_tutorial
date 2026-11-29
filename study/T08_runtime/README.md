# T08 · 运行时观察与性能：ldd / strace / LD_PRELOAD / gprof / gcov / perf

## 学习目标

- 用 `ldd`、`LD_DEBUG` 看动态链接依赖与加载过程。
- 用 `strace` 看程序发起了哪些系统调用。
- 用 `LD_PRELOAD` 做函数插桩。
- 用 `gprof`/`gcov` 做性能热点与覆盖率分析。
- 了解 `perf` 的用途与常见权限限制。

## 前置知识

- L06 动态链接；T07 binutils。

## 1. 动态依赖：`ldd` 与 `LD_DEBUG`

```text
$ ldd io_demo.out
	linux-vdso.so.1 (...)
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (...)
	/lib64/ld-linux-x86-64.so.2 (...)
```

`LD_DEBUG=libs` 会打印动态链接器搜索库的过程：

```text
find library=libc.so.6 [0]; searching
 search cache=/etc/ld.so.cache
  trying file=/lib/x86_64-linux-gnu/libc.so.6
calling init: /lib64/ld-linux-x86-64.so.2
```

## 2. 系统调用：`strace`

```text
$ strace -c ./io_demo.out
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 31.47    0.000045          11         4           openat
 27.97    0.000040          10         4           write
 13.99    0.000020           4         5           read
 13.29    0.000019          19         1           unlink
  8.39    0.000012           2         5           fstat
  ...
```

- `openat/write/read/unlink` 对应程序里的 `fopen/fprintf/fgets/remove`。
- `strace -e trace=openat,read,write ./prog` 可以只看关心的系统调用。

## 3. 函数插桩：`LD_PRELOAD`

`preload.c` 自己实现了一个 `puts`：

```c
int puts(const char *s)
{
    return printf("[preload puts] %s\n", s);
}
```

```bash
gcc -fPIC -shared preload.c -o libpreload.so
LD_PRELOAD=./libpreload.so ./io_demo.out
```

实测：

```text
== 正常 ==
done
== LD_PRELOAD ==
[preload puts] done
```

`LD_PRELOAD` 让动态链接器**优先**加载你指定的库，从而替换同名函数（常用于打补丁、调试、mock）。

## 4. 性能热点：`gprof`

```bash
gcc -pg io_demo.c -o io_demo_pg.out
./io_demo_pg.out
gprof ./io_demo_pg.out gmon.out
```

实测：

```text
Flat profile:
  %   cumulative   self              self     total
 time   seconds   seconds    calls  ms/call  ms/call  name
100.00      0.03     0.03        1    30.00    30.00  fib
```

`fib` 是绝对热点。`-pg` 会插入采样/调用统计代码，适合 CPU 密集型的粗粒度分析。

## 5. 覆盖率：`gcov`

```bash
gcc --coverage -c io_demo.c -o io_demo_cov.o
gcc --coverage io_demo_cov.o -o io_demo_cov.out
./io_demo_cov.out
gcov -b io_demo_cov.o
```

实测：

```text
File 'io_demo.c'
Lines executed:84.00% of 25
Branches executed:100.00% of 10
Taken at least once:80.00% of 10
Creating 'io_demo.c.gcov'
```

打开 `io_demo.c.gcov` 能看到每行执行次数（`#####` 表示没执行到），用来找“测试没覆盖的分支”。

## 6. `perf`（本机受限）

```bash
perf stat ./io_demo.out
```

本机 `perf_event_paranoid = 4`，硬件计数器被禁用，输出类似：

```text
<not supported>  cpu_core/cpu-cycles/u
```

要使用完整 perf，需要（需要 root）：

```bash
sudo sysctl -w kernel.perf_event_paranoid=1
perf stat ./prog
perf record -g ./prog
perf report
```

`perf` 适合采样 CPU 热点、缓存命中、分支预测等；受限时可用 `gprof`/`gcov` 替代。

## 7. 工具选择

```mermaid
flowchart LR
    A["想观察什么?"] --> B{"动态依赖/加载"}
    A --> C{"系统调用"}
    A --> D{"函数热点"}
    A --> E{"测试覆盖"}
    A --> F{"CPU/缓存采样"}
    B --> B1["ldd / LD_DEBUG"]
    C --> C1["strace"]
    D --> D1["gprof / perf"]
    E --> E1["gcov"]
    F --> F1["perf（需权限）"]
```

## 8. 编译与观察

```bash
cd study/T08_runtime
make            # io_demo.out + libpreload.so
make run
make ldd
make lddebug
make strace
make preload
make prof
make cov
make perf       # 可能受限
make inspect    # 一次跑多个
```

## 9. 真实运行输出

```text
lines = 1000, fib(35) = 9227465
done
```

## 10. 常见坑

- **`ldd` 有安全风险**：对不可信程序不要直接 `ldd`（某些实现会执行程序），可用 `objdump -p | grep NEEDED`。
- **`strace` 很慢**：会显著拖慢程序，只用于观察，不要用于压测。
- **`LD_PRELOAD` 全局生效**：会同时影响子进程；注意清理环境变量。
- **`gprof` 需要 `-pg`**：不加就没有 `gmon.out`；且对多线程/共享库支持有限。
- **`gcov` 需要 `--coverage`**：并且要保留 `.gcno/.gcda`；先编译成 `.o` 更稳。
- **`perf` 权限**：`perf_event_paranoid` 太高会看不到硬件事件。

## 11. 练习（答案在 `answer/`）

1. 用 `strace -e trace=openat,read,write ./io_demo.out` 观察文件操作。
2. 改 `preload.c`，让 `puts` 在输出前加时间戳/前缀，并验证。
3. 用 `gcov` 打开 `.gcov` 文件，找出没有执行到的行，并想办法覆盖它。

<details>
<summary>参考答案</summary>

1. 能看到 `openat` 打开 `t08_demo.txt`、多次 `write`、`read`，最后 `unlink`。
2. 在 `puts` 里先 `printf("[T] ")` 再输出；`LD_PRELOAD` 运行验证。
3. `#####` 行是未执行代码（如错误分支）；构造 `fopen` 失败的场景可覆盖。

</details>

## 12. 小结

- `ldd/LD_DEBUG` 看动态依赖，`strace` 看系统调用。
- `LD_PRELOAD` 做函数级插桩，`gprof/gcov` 做热点与覆盖率。
- `perf` 功能强但常受权限限制。
- 到这里，C 语言 + 底层 + 工具链的完整闭环就打通了。

## 🍎🧩 跨平台差异

- macOS：`otool -L` 替代 `ldd`，`dtrace`/`Instruments` 替代 `strace/perf`。
- Windows：`Dependencies.exe`/`dumpbin /dependents`，`Process Monitor`/`ETW` 替代 `strace/perf`。
- `LD_PRELOAD` 对应 macOS 的 `DYLD_INSERT_LIBRARIES`（有 SIP 限制）。
