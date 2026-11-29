#ifndef PAGER_H
#define PAGER_H

#include <stdint.h>

#define PAGE_SIZE       4096
#define TABLE_MAX_PAGES 100

/*
 * Pager：负责“按页”读写数据库文件，并缓存已加载的页。
 *   - 每页固定 4096 字节；
 *   - 第一次访问某页时从文件读（或清零）；
 *   - 修改后调用 pager_mark_dirty，关闭时统一刷盘。
 */
typedef struct {
    int      fd;                          /* 文件描述符 */
    uint32_t num_pages;                   /* 文件当前有多少页 */
    void    *pages[TABLE_MAX_PAGES];      /* 页缓存 */
    int      dirty[TABLE_MAX_PAGES];      /* 哪些页被修改过 */
} Pager;

Pager *pager_open(const char *filename);
void  *pager_get_page(Pager *pager, uint32_t page_num);
void   pager_mark_dirty(Pager *pager, uint32_t page_num);
void   pager_flush(Pager *pager);
void   pager_close(Pager *pager);

#endif /* PAGER_H */
