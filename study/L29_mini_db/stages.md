# L29 mini-db · 分阶段任务

每个阶段都能独立编译、运行、验证；建议按顺序做，做完一个 stage 再进入下一个。

## S1 · REPL 与输入

**目标**：能读一行、响应 `.exit`、识别 `insert/select` 并给出提示。

**任务**
- `InputBuffer`：`getline` + 去掉行尾换行。
- `.exit` 关闭数据库并退出；`.help` 打印命令。
- `prepare_statement` 解析 `insert <id> <user> <email>` 与 `select`。

**验收**
```bash
printf 'insert 1 a a@b\nselect\n.exit\n' | ./minidb.out s1.db
```
能看到提示与（尚未持久化的）结果。

## S2 · Row 序列化

**目标**：把 `Row` 稳定地编码成 102 字节。

**任务**
- `serialize_row` / `deserialize_row` 按固定偏移 `memcpy`。
- 写 `tests/test_row.c` 做 round-trip 断言。

**验收**
```bash
make tests/test_row.out && ./tests/test_row.out
# test_row OK (ROW_SIZE=102)
```

## S3 · Pager

**目标**：按 4096 字节页读写文件，带缓存与脏页刷盘。

**任务**
- `pager_open`：`open` + `lseek` 计算页数。
- `pager_get_page`：命中缓存；否则 `pread` 或清零。
- `pager_flush` / `pager_close`：`pwrite` 脏页、释放缓存。

**验收**
- 插入少量数据后 `ls -l *.db` 应为 4096 的整数倍。
- 用 gdb 断在 `pager_get_page`，观察 `page_num` 与缓存命中。

## S4 · Table / Cursor

**目标**：把行放进页，支持插入、查重、全表扫描、持久化。

**任务**
- 页头 `num_rows`；`ROWS_PER_PAGE = 40`。
- `table_insert`：查重 + 找空位 + 新页。
- `table_select_all`：用 `Cursor` 遍历。
- 关闭时刷盘；重新打开能读回。

**验收**
```bash
make test
# test_row OK / test_cli OK
```
`test_cli.sh` 会插入 45 条，验证跨两页且文件大小 = 8192。

## S5 · 索引（可选/进阶）

**目标**：把线性扫描升级为索引（二选一）。

**方案 A（简单）**：页内行按 id 排序插入，查询用二分。
**方案 B（进阶）**：实现 B-tree 叶子分裂，对照 `db.c` 的 `leaf_node_*`。

**验收**
- 插入随机 id，查询仍正确；
- `make test` 通过；
- 用 ASan 跑一遍无越界/泄漏。

## 建议的调试练习

1. 把 `ROWS_PER_PAGE` 人为改大 1，用 ASan 观察页内越界。
2. 注释掉 `pager_mark_dirty`，验证“重开数据丢失”，理解脏页机制。
3. 用 gdb 在 `table_insert` 断下，打印 `*row`、`*page_num_rows(page)`、页内槽位地址。
