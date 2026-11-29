# L25 练习参考答案

## 练习 1：可增长动态数组

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int   *data;
    size_t len;
    size_t cap;
} IntVec;

static int vec_push(IntVec *v, int x)
{
    if (v->len == v->cap) {
        size_t newcap = (v->cap == 0) ? 4 : v->cap * 2;
        int *tmp = realloc(v->data, newcap * sizeof(int));
        if (tmp == NULL) {
            return -1;          /* 失败时原 v->data 仍然有效 */
        }
        v->data = tmp;
        v->cap = newcap;
    }
    v->data[v->len++] = x;
    return 0;
}

int main(void)
{
    IntVec v = {0};
    for (int i = 1; i <= 10; i++) {
        if (vec_push(&v, i * i) != 0) {
            return 1;
        }
    }
    for (size_t i = 0; i < v.len; i++) {
        printf("%d ", v.data[i]);
    }
    printf("\n");
    free(v.data);
    return 0;
}
```

要点：`realloc` 结果先存临时变量；`len/cap` 分开维护；最后只 `free` 一次。

## 练习 2：修复错误

原代码：

```c
int *p = malloc(4 * sizeof(int));
p = realloc(p, 8 * sizeof(int));   /* 若失败，p 变 NULL，原块泄漏 */
free(p);
free(p);                            /* 重复 free */
```

修复：

```c
int *p = malloc(4 * sizeof(int));
if (p == NULL) {
    return 1;
}

int *tmp = realloc(p, 8 * sizeof(int));
if (tmp == NULL) {
    free(p);        /* realloc 失败，原指针仍有效，先释放再返回 */
    return 1;
}
p = tmp;

/* ...使用 p... */

free(p);            /* 只释放一次 */
p = NULL;           /* 好习惯：避免悬空指针 */
```

## 练习 3：`chunk size = 0x21`

`0x21` 的二进制是 `0b0010_0001`：

- 低 3 位是标志：bit0 = `PREV_INUSE`（前一个块正在使用），bit1/bit2 = 0；
- 去掉标志后 size = `0x20 = 32` 字节，这是整个 chunk 的大小（含头部/对齐）。

`malloc_usable_size` 返回的是**这块 chunk 里能安全使用的字节数**（本例 24），
它可能大于你请求的 16，因为块按 16 字节对齐且有最小块大小，剩余空间也能用。
