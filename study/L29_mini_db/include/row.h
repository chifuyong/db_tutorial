#ifndef ROW_H
#define ROW_H

#include <stdint.h>
#include <stddef.h>

/* 字段长度上限（不含结尾 '\0'） */
#define USERNAME_MAX 32
#define EMAIL_MAX    64

typedef struct {
    uint32_t id;
    char     username[USERNAME_MAX + 1];
    char     email[EMAIL_MAX + 1];
} Row;

/*
 * 一行“序列化”后的固定大小（字节）。
 * 4 + 33 + 65 = 102，手工按偏移写入，避免结构体 padding 进入文件。
 */
#define ROW_SIZE (sizeof(uint32_t) + (USERNAME_MAX + 1) + (EMAIL_MAX + 1))

void serialize_row(const Row *src, void *dest);
void deserialize_row(const void *src, Row *dest);
void print_row(const Row *row);

#endif /* ROW_H */
