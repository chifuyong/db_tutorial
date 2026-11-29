/*
 * row.c —— Row 的序列化 / 反序列化
 *
 * 关键：不要用 fwrite(&row, sizeof row, ...) 直接写结构体！
 * 结构体里可能有 padding，且字节序依赖本机。这里按固定偏移逐字段拷贝，
 * 保证“序列化格式”是确定的 102 字节。
 */

#include "row.h"
#include <stdio.h>
#include <string.h>
#include <inttypes.h>

/* 序列化后的字段偏移（单位：字节） */
#define ID_OFFSET       0
#define USERNAME_OFFSET (ID_OFFSET + sizeof(uint32_t))
#define EMAIL_OFFSET    (USERNAME_OFFSET + (USERNAME_MAX + 1))

_Static_assert(ROW_SIZE == 102, "ROW_SIZE layout changed");

void serialize_row(const Row *src, void *dest)
{
    char *d = (char *)dest;
    memcpy(d + ID_OFFSET, &src->id, sizeof src->id);
    memcpy(d + USERNAME_OFFSET, src->username, USERNAME_MAX + 1);
    memcpy(d + EMAIL_OFFSET, src->email, EMAIL_MAX + 1);
}

void deserialize_row(const void *src, Row *dest)
{
    const char *s = (const char *)src;
    memcpy(&dest->id, s + ID_OFFSET, sizeof dest->id);
    memcpy(dest->username, s + USERNAME_OFFSET, USERNAME_MAX + 1);
    memcpy(dest->email, s + EMAIL_OFFSET, EMAIL_MAX + 1);
}

void print_row(const Row *row)
{
    printf("(%" PRIu32 ", %s, %s)\n", row->id, row->username, row->email);
}
