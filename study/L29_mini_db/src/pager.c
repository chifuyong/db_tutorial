/*
 * pager.c —— 按页读写数据库文件
 *
 * 这是“磁盘 <-> 内存”的桥梁：上层只看到 void* 页，不关心文件偏移。
 */

#include "pager.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

Pager *pager_open(const char *filename)
{
    int fd = open(filename, O_RDWR | O_CREAT, 0644);
    if (fd < 0) {
        perror("open");
        return NULL;
    }

    off_t size = lseek(fd, 0, SEEK_END);
    if (size < 0) {
        perror("lseek");
        close(fd);
        return NULL;
    }

    Pager *pager = calloc(1, sizeof *pager);
    if (pager == NULL) {
        close(fd);
        return NULL;
    }

    pager->fd = fd;
    pager->num_pages = (uint32_t)((size + PAGE_SIZE - 1) / PAGE_SIZE);
    return pager;
}

void *pager_get_page(Pager *pager, uint32_t page_num)
{
    if (page_num >= TABLE_MAX_PAGES) {
        fprintf(stderr, "page %u out of range\n", page_num);
        return NULL;
    }

    if (pager->pages[page_num] == NULL) {
        void *page = malloc(PAGE_SIZE);
        if (page == NULL) {
            return NULL;
        }

        if (page_num < pager->num_pages) {
            ssize_t n = pread(pager->fd, page, PAGE_SIZE,
                              (off_t)page_num * PAGE_SIZE);
            if (n < 0) {
                perror("pread");
                free(page);
                return NULL;
            }
            if (n < PAGE_SIZE) {
                memset((char *)page + n, 0, PAGE_SIZE - (size_t)n);
            }
        } else {
            memset(page, 0, PAGE_SIZE);   /* 新页 */
            pager->num_pages = page_num + 1;
        }

        pager->pages[page_num] = page;
    }

    return pager->pages[page_num];
}

void pager_mark_dirty(Pager *pager, uint32_t page_num)
{
    pager->dirty[page_num] = 1;
}

void pager_flush(Pager *pager)
{
    for (uint32_t i = 0; i < pager->num_pages; i++) {
        if (pager->pages[i] != NULL && pager->dirty[i]) {
            ssize_t n = pwrite(pager->fd, pager->pages[i], PAGE_SIZE,
                               (off_t)i * PAGE_SIZE);
            if (n != PAGE_SIZE) {
                perror("pwrite");
            }
            pager->dirty[i] = 0;
        }
    }
}

void pager_close(Pager *pager)
{
    if (pager == NULL) {
        return;
    }
    pager_flush(pager);
    for (uint32_t i = 0; i < pager->num_pages; i++) {
        free(pager->pages[i]);
    }
    close(pager->fd);
    free(pager);
}
