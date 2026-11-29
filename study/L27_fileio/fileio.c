/*
 * ============================================================================
 * L27 fileio.c —— 文件 IO：文本 vs 二进制
 * ============================================================================
 *
 * C 标准库的文件操作核心：
 *   fopen / fclose       打开/关闭
 *   fprintf / fgets      文本读写（按字符/行）
 *   fwrite / fread       二进制读写（按字节块）
 *   fseek / ftell        定位 / 获取当前位置（常用于求文件大小）
 *
 * 重要区别：
 *   - 文本模式会做换行转换（Windows 上 \n <-> \r\n），适合人类阅读；
 *   - 二进制模式按原样读写，适合结构体/图片等。
 *
 * 注意：直接把结构体 fwrite 到文件，会带上 padding 和本机字节序，
 * 跨平台/跨编译器不可移植（L29 会讲更稳健的序列化）。
 */

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

/* 二进制记录：注意 double 会导致 padding（sizeof 可能是 32 而不是 28） */
typedef struct {
    uint32_t id;
    char     name[16];
    double   score;
} Record;

static int write_text(const char *path)
{
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        perror("fopen(text)");
        return -1;
    }
    fprintf(f, "line1: hello\n");
    fprintf(f, "line2: %d\n", 42);
    fclose(f);
    return 0;
}

static void read_text(const char *path)
{
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        perror("fopen(read text)");
        return;
    }
    char line[128];
    while (fgets(line, sizeof line, f) != NULL) {
        printf("TEXT> %s", line);   /* line 里已含 '\n' */
    }
    fclose(f);
}

static long file_size(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (f == NULL) {
        perror("fopen(size)");
        return -1;
    }
    if (fseek(f, 0, SEEK_END) != 0) {   /* 移到文件末尾 */
        perror("fseek");
        fclose(f);
        return -1;
    }
    long size = ftell(f);               /* 当前位置即文件大小 */
    fclose(f);
    return size;
}

int main(void)
{
    const char *text_path = "demo.txt";
    const char *bin_path  = "demo.bin";

    printf("==== 文本写 ====\n");
    if (write_text(text_path) != 0) {
        return 1;
    }

    printf("\n==== 文本读 ====\n");
    read_text(text_path);
    printf("文本文件大小 = %ld 字节\n", file_size(text_path));

    printf("\n==== 二进制写 ====\n");
    Record recs[3] = {
        { 1, "alice", 91.5 },
        { 2, "bob",   82.0 },
        { 3, "carol", 77.5 },
    };
    printf("sizeof(Record) = %zu\n", sizeof(Record));

    FILE *f = fopen(bin_path, "wb");
    if (f == NULL) {
        perror("fopen(bin write)");
        return 1;
    }
    size_t written = fwrite(recs, sizeof(Record), 3, f);
    fclose(f);
    printf("写入记录数 = %zu\n", written);

    printf("\n==== 二进制读 ====\n");
    f = fopen(bin_path, "rb");
    if (f == NULL) {
        perror("fopen(bin read)");
        return 1;
    }

    /* 用 fseek/ftell 得到文件里有几条记录 */
    fseek(f, 0, SEEK_END);
    long bsize = ftell(f);
    rewind(f);                       /* 回到开头 */
    printf("二进制文件大小 = %ld 字节, 记录数 = %ld\n",
           bsize, bsize / (long)sizeof(Record));

    Record in[3];
    size_t n = fread(in, sizeof(Record), 3, f);
    fclose(f);
    printf("读入记录数 = %zu\n", n);
    for (size_t i = 0; i < n; i++) {
        printf("REC> id=%-2" PRIu32 " name=%-6s score=%.1f\n",
               in[i].id, in[i].name, in[i].score);
    }

    return 0;
}
