#ifndef TABLE_H
#define TABLE_H

#include <stdint.h>
#include "row.h"
#include "pager.h"

/*
 * 页内布局：
 *   [0..3]  uint32_t num_rows（本页已用行数）
 *   [4..7]  保留
 *   [8..]   行槽位，每个 ROW_SIZE 字节
 */
#define PAGE_HEADER_SIZE 8
#define ROWS_PER_PAGE    ((PAGE_SIZE - PAGE_HEADER_SIZE) / ROW_SIZE)

typedef struct {
    Pager *pager;
} Table;

typedef struct {
    Table   *table;
    uint32_t page_num;
    uint32_t row_num;
    int      end_of_table;
} Cursor;

/* 返回值约定 */
#define TABLE_OK          0
#define TABLE_FULL       (-1)
#define TABLE_DUPLICATE  (-2)

Table *table_open(const char *filename);
void   table_close(Table *table);

int    table_insert(Table *table, const Row *row);
void   table_select_all(Table *table);

Cursor *cursor_start(Table *table);
int     cursor_next(Cursor *cursor, Row *out);   /* 1=有数据, 0=结束 */
void    cursor_close(Cursor *cursor);

#endif /* TABLE_H */
