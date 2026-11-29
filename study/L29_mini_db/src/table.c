/*
 * table.c —— 表：把行放进“页”，并支持遍历
 *
 * 这是 mini-db 的核心：
 *   - 插入：先查重，再找有空位的页；没有就开新页；
 *   - 查询：按页、按行反序列化后打印；
 *   - Cursor：帮助调用者逐个访问所有行。
 *
 * 注意：这里用“线性扫描”查重/查询，是教学版；真正的数据库会用索引/B-tree。
 */

#include "table.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *page_num_rows(void *page)
{
    return (uint32_t *)page;
}

static void *page_row_slot(void *page, uint32_t row_num)
{
    return (char *)page + PAGE_HEADER_SIZE + (size_t)row_num * ROW_SIZE;
}

Table *table_open(const char *filename)
{
    Pager *pager = pager_open(filename);
    if (pager == NULL) {
        return NULL;
    }

    Table *table = malloc(sizeof *table);
    if (table == NULL) {
        pager_close(pager);
        return NULL;
    }
    table->pager = pager;
    return table;
}

void table_close(Table *table)
{
    if (table == NULL) {
        return;
    }
    pager_close(table->pager);
    free(table);
}

static int row_exists(Table *table, uint32_t id)
{
    for (uint32_t p = 0; p < table->pager->num_pages; p++) {
        void *page = pager_get_page(table->pager, p);
        if (page == NULL) {
            return 0;
        }
        uint32_t n = *page_num_rows(page);
        for (uint32_t i = 0; i < n; i++) {
            Row r;
            deserialize_row(page_row_slot(page, i), &r);
            if (r.id == id) {
                return 1;
            }
        }
    }
    return 0;
}

int table_insert(Table *table, const Row *row)
{
    if (row_exists(table, row->id)) {
        return TABLE_DUPLICATE;
    }

    /* 先找还有空位的页 */
    for (uint32_t p = 0; p < table->pager->num_pages; p++) {
        void *page = pager_get_page(table->pager, p);
        if (page == NULL) {
            return TABLE_FULL;
        }
        uint32_t *n = page_num_rows(page);
        if (*n < ROWS_PER_PAGE) {
            serialize_row(row, page_row_slot(page, *n));
            (*n)++;
            pager_mark_dirty(table->pager, p);
            return TABLE_OK;
        }
    }

    /* 所有页都满了：开新页 */
    uint32_t p = table->pager->num_pages;
    void *page = pager_get_page(table->pager, p);
    if (page == NULL) {
        return TABLE_FULL;
    }
    uint32_t *n = page_num_rows(page);
    *n = 1;
    serialize_row(row, page_row_slot(page, 0));
    pager_mark_dirty(table->pager, p);
    return TABLE_OK;
}

void table_select_all(Table *table)
{
    /* 用 Cursor 遍历，顺便验证游标逻辑 */
    Cursor *cursor = cursor_start(table);
    if (cursor == NULL) {
        return;
    }

    Row row;
    while (cursor_next(cursor, &row)) {
        print_row(&row);
    }
    cursor_close(cursor);
}

Cursor *cursor_start(Table *table)
{
    Cursor *cursor = calloc(1, sizeof *cursor);
    if (cursor == NULL) {
        return NULL;
    }
    cursor->table = table;
    cursor->page_num = 0;
    cursor->row_num = 0;
    cursor->end_of_table = 0;
    return cursor;
}

int cursor_next(Cursor *cursor, Row *out)
{
    Table *table = cursor->table;

    while (cursor->page_num < table->pager->num_pages) {
        void *page = pager_get_page(table->pager, cursor->page_num);
        if (page == NULL) {
            cursor->end_of_table = 1;
            return 0;
        }
        uint32_t n = *page_num_rows(page);
        if (cursor->row_num < n) {
            deserialize_row(page_row_slot(page, cursor->row_num), out);
            cursor->row_num++;
            return 1;
        }
        cursor->page_num++;
        cursor->row_num = 0;
    }

    cursor->end_of_table = 1;
    return 0;
}

void cursor_close(Cursor *cursor)
{
    free(cursor);
}
