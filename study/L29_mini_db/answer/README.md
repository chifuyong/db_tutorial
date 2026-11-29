# L29 练习参考答案

## 练习 1：实现 `.find <id>`

在 `do_meta_command` 里加一段解析，用 Cursor 遍历：

```c
if (strncmp(input_buffer->buffer, ".find", 5) == 0) {
    int id = 0;
    if (sscanf(input_buffer->buffer, ".find %d", &id) != 1) {
        printf("usage: .find <id>\n");
        return META_COMMAND_SUCCESS;
    }

    Cursor *cursor = cursor_start(table);
    Row row;
    int found = 0;
    while (cursor_next(cursor, &row)) {
        if (row.id == (uint32_t)id) {
            print_row(&row);
            found = 1;
            break;
        }
    }
    cursor_close(cursor);

    if (!found) {
        printf("not found: %d\n", id);
    }
    return META_COMMAND_SUCCESS;
}
```

注意：

- `.find` 要在 `.exit/.help/...` 的判断序列里加，且放在“未识别”返回之前。
- Cursor 是只读遍历；遍历过程中不要插入/删除（本项目没有处理游标失效）。

## 练习 2：删除方案对比

### 方案 A：软删除（tombstone）

- 在 `Row` 里加一个 `uint8_t deleted` 标志（或单独位图）；
- 删除只是置位，查询/查重时跳过被删行；
- 优点：实现简单、不需要移动数据、游标稳定；
- 缺点：空间不回收，文件只增不减；查询要跳过墓碑，越来越慢。

### 方案 B：压缩（compaction）

- 删除后重写当前页（把后面的行前移），必要时重写文件；
- 优点：回收空间；
- 缺点：实现复杂（页内移动、跨页）、可能影响正在使用的游标、需要小心一致性与崩溃恢复。

生产数据库通常两者结合：**软删除 + 后台压缩/VACUUM**，并配 WAL 保证崩溃一致性。

## 练习 3：`xxd` 看到的页结构

插入 45 条后，文件应为 2 页 = 8192 字节。用：

```bash
xxd -l 16 test_cli_multi.db
xxd -s 0x1000 -l 16 test_cli_multi.db
```

- `0x0000`：第一页开头 4 字节是 `num_rows`（小端），本页放 40 条，所以是 `28 00 00 00`；
  后面 `00 00 00 00` 是保留字段；再往后偏移 8 就是第一条行的序列化数据。
- `0x1000`：第二页开头，`num_rows = 5`（`05 00 00 00`），因为 45 - 40 = 5 条。

这也解释了为什么 `test_cli.sh` 里断言 `wc -c == 8192`：两页、每页 4096 字节。
