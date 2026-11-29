# L27 练习参考答案

## 练习 1：统计文本行数

```c
#include <stdio.h>

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    long lines = 0;
    char buf[256];
    while (fgets(buf, sizeof buf, f) != NULL) {
        lines++;
    }

    if (ferror(f)) {
        perror("fgets");
        fclose(f);
        return 1;
    }

    fclose(f);
    printf("%ld lines\n", lines);
    return 0;
}
```

要点：循环条件是 `fgets(...) != NULL`，而不是 `!feof(f)`；结束后用 `ferror` 区分“正常 EOF”和“读错误”。

## 练习 2：逐字段序列化

不要写：

```c
fwrite(&rec, sizeof rec, 1, f);   /* 带 padding、字节序、对齐问题 */
```

改成逐字段：

```c
#include <stdint.h>

typedef struct {
    uint32_t id;
    char     name[16];
    double   score;
} Record;

static int write_record(FILE *f, const Record *r)
{
    if (fwrite(&r->id, sizeof r->id, 1, f) != 1) return -1;
    if (fwrite(r->name, 1, sizeof r->name, f) != sizeof r->name) return -1;
    if (fwrite(&r->score, sizeof r->score, 1, f) != 1) return -1;
    return 0;
}

static int read_record(FILE *f, Record *r)
{
    if (fread(&r->id, sizeof r->id, 1, f) != 1) return -1;
    if (fread(r->name, 1, sizeof r->name, f) != sizeof r->name) return -1;
    if (fread(&r->score, sizeof r->score, 1, f) != 1) return -1;
    return 0;
}
```

好处：

- 不会把 padding 写进文件，文件内容可复现；
- 可以显式规定字节序（例如都转成小端再写）；
- 跨编译器/跨平台可以按同一格式解析。

> 真正的稳定格式还要规定每个字段的宽度、字节序、变长字段长度等；L29 会做一个小的序列化层。

## 练习 3：`ffff ffff` 是什么

`Record` 的布局是：

```text
偏移 0..3   : id（4 字节）
偏移 4..19  : name[16]
偏移 20..23 : padding（4 字节）
偏移 24..31 : score（8 字节）
```

`name` 只保证写到 `\0` 为止，后面的字节（包括 padding）**没有初始化**，
它们保留的是栈上原来的内容。本例恰好是 `ff ff ff ff`，换个运行环境可能不同。

格式稳定的文件不应包含这种“随机填充”，所以要用逐字段写，只写有意义的字段。
