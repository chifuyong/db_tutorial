# L29 · mini-db 项目：把前面所有知识拼起来

> 目标：做一个**贴近 db_tutorial** 的小数据库：REPL、行序列化、分页持久化、线性表、游标。
> 同时把 L01–L28 的知识（结构体、指针、内存、文件 IO、预处理、构建、调试）全部用上。

## 1. 项目结构

```
L29_mini_db/
├── README.md
├── stages.md            # 5 个阶段的任务与验收
├── Makefile
├── include/  row.h pager.h table.h repl.h
├── src/      row.c pager.c table.c repl.c main.c
├── tests/    test_row.c test_cli.sh
└── answer/   练习参考答案
```

## 2. 总体架构

```mermaid
flowchart LR
    U["用户输入"] --> R["repl.c<br/>InputBuffer / prepare / execute"]
    R --> T["table.c<br/>Table / Cursor"]
    T --> P["pager.c<br/>页缓存 / pread / pwrite"]
    P --> F["数据库文件<br/>若干 4096 字节页"]
    T --> S["row.c<br/>serialize / deserialize"]
```

与 `db_tutorial/db.c` 的对应：

| 本项目 | db.c 参考 |
|---|---|
| `InputBuffer` / REPL | db.c:10、db.c:998 |
| `Row` / 序列化 | db.c:38、db.c:323 |
| `Pager` / `get_page` | db.c:64、db.c:231 |
| `Table` / `Cursor` | db.c:71、db.c:76 |
| 线性表（本项目） | db.c 的 B-tree（进阶可替换） |

## 3. 磁盘格式（本项目自定义）

### 行序列化 = 102 字节

```mermaid
packet-beta
title Row 的序列化布局（102 字节 = 816 位）
0-31: "id（4 字节）"
32-295: "username[33]（33 字节，含 NUL）"
296-815: "email[65]（65 字节，含 NUL）"
```

按固定偏移逐字段 `memcpy`，**不写结构体 padding**（L27 讲过的坑）。

### 页布局 = 4096 字节

```mermaid
block-beta
  columns 1
  hdr["偏移 0..7：num_rows（uint32）+ 保留"]
  r0["偏移 8：第 0 行（102 字节）"]
  r1["偏移 110：第 1 行"]
  dots["..."]
  rn["最多 40 行 / 页"]
  hdr --> r0 --> r1 --> dots --> rn
```

实测常量：

```text
ROW_SIZE       = 102
PAGE_SIZE      = 4096
ROWS_PER_PAGE  = 40
TABLE_MAX_PAGES= 100
```

## 4. 编译、运行、测试

```bash
cd study/L29_mini_db
make            # 构建 minidb.out
make test       # 单元测试 + 端到端测试（含多页、持久化）
make inspect    # 常量 + 示例会话

./minidb.out my.db
minidb > insert 1 alice alice@example.com
minidb > insert 2 bob bob@example.com
minidb > select
minidb > .constants
minidb > .exit
```

## 5. 真实输出（本机实测）

`.constants`：

```text
ROW_SIZE       = 102
PAGE_SIZE      = 4096
ROWS_PER_PAGE  = 40
TABLE_MAX_PAGES= 100
```

示例会话：

```text
minidb > Executed.
minidb > Executed.
minidb > (1, alice, alice@example.com)
(2, bob, bob@example.com)
Executed.
```

测试：

```text
test_row OK (ROW_SIZE=102)
test_cli OK
```

`test_cli.sh` 里包含：插入、重复键、重新打开验证持久化、插入 45 条验证**跨两页**（文件大小 = 8192）。

## 6. 🧠 内存与 IO 视角

| 数据 | 在哪里 | 说明 |
|---|---|---|
| `Table` / `Pager` / `Cursor` | 堆（malloc） | 运行时对象 |
| 页缓存 `pages[100]` | 堆（每页 4096） | 最多 100 页常驻 |
| 一行 `Row` | 栈（局部变量） | 序列化后拷进页 |
| 数据库文件 | 磁盘 | 每页 4096，`pwrite` 刷盘 |

- `pager_get_page` 第一次访问某页时 `pread`（或清零），之后命中缓存。
- 修改后用 `pager_mark_dirty` 标记，`table_close -> pager_close -> pager_flush` 统一 `pwrite`。
- **没有 `fsync`**：操作系统崩溃时可能丢最近的写；生产级数据库需要 WAL/fsync，这里从简。

## 7. 5 个阶段（详见 `stages.md`）

1. **S1 REPL**：`InputBuffer/getline`、`.exit`、解析 `insert/select`。
2. **S2 Row 序列化**：固定布局 + `memcpy` + round-trip 测试。
3. **S3 Pager**：`open/pread/pwrite`、页缓存、懒加载、刷盘。
4. **S4 Table/Cursor**：插入、查重、全表扫描、持久化、跨页。
5. **S5 索引（可选）**：排序 + 二分，或只做叶子分裂（对照 db.c 的 `leaf_node_*`）。

## 8. gdb / Sanitizer 实战

```bash
# 看插入过程
gdb -q ./minidb.out
(gdb) break table_insert
(gdb) run demo.db
(gdb) print *row
(gdb) bt
(gdb) x/16gx page

# 用 ASan 跑测试，抓内存错误/泄漏
make clean
make CFLAGS="-std=c11 -g -O0 -D_POSIX_C_SOURCE=200809L -Iinclude -fsanitize=address,undefined -fno-omit-frame-pointer"
make test
```

建议练习：故意把 `ROWS_PER_PAGE` 改大 1，用 ASan 抓越界写，理解“页内边界”的重要性。

## 9. 常见坑

- **直接 fwrite 结构体**：padding/字节序问题（本项目已用逐字段序列化）。
- **忘记标记 dirty**：修改不落盘，重开数据库数据丢失。
- **页号越界**：`pager_get_page` 检查 `>= TABLE_MAX_PAGES`，否则写坏内存。
- **重复键**：用线性扫描查重，O(n)；真正的数据库用索引。
- **并发**：本项目没有锁，不能多进程同时写。
- **崩溃一致性**：没有 WAL/fsync，不能保证断电后一致。
- **定长字段**：username/email 超长会被截断（`sscanf` 宽度 + `snprintf`）。
- **游标失效**：插入/删除后游标位置需要重新考虑（本项目只读遍历）。

## 10. 练习（答案在 `answer/`）

1. 实现 `.find <id>`：遍历所有行，打印匹配的那一行。
2. 设计一个删除方案：软删除（标记）与压缩（重写页），比较优缺点。
3. 插入 45 条后，用 `xxd` 看数据库文件，解释前 8 字节和 `0x1000` 处分别是什么。

<details>
<summary>参考答案</summary>

1. 在 `do_meta_command` 里解析 `.find`，用 `cursor_start/cursor_next` 比较 `row.id`。
2. 软删除：行里加 `deleted` 标志，查询跳过，简单但空间不回收；压缩：重建页/文件，回收空间但复杂。
3. 文件 8192 字节 = 2 页；每页开头 4 字节是 `num_rows`（小端），`0x1000` 是第二页的开头。

</details>

## 11. 从“熟练”到“精通”的下一步

这个项目已经覆盖了「写、读、存、调试」的完整闭环。继续进阶可以：

- 给 Table 加**索引**（排序数组 + 二分，或 B-tree 叶子分裂，对照 `db.c`）。
- 加**事务/WAL**，理解崩溃一致性。
- 加**并发控制**（锁/MVCC）。
- 用 `perf`/`gprof` 分析热点，用 `strace` 看系统调用。
- 读 SQLite/Redis 的 C 源码，对照自己实现。

> 记住：**精通 C 靠的是项目和踩坑，不是看完教程**。L29 是把知识变成工程能力的第一步。

## 🍎🧩 跨平台差异

- `pread/pwrite/getline` 是 POSIX；Windows 需 `_read/_write` 或 `ReadFile/WriteFile`。
- 本项目直接把整数按本机字节序写入文件；跨平台格式应显式规定小端/大端并转换。
- 路径分隔符、文件锁、`fsync` 语义各平台不同。
