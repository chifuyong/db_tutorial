/* tests/test_row.c —— Row 序列化 round-trip 单元测试 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "row.h"

int main(void)
{
    Row in = { 7, "alice", "alice@example.com" };
    unsigned char buf[ROW_SIZE];

    serialize_row(&in, buf);

    Row out;
    memset(&out, 0, sizeof out);
    deserialize_row(buf, &out);

    assert(out.id == in.id);
    assert(strcmp(out.username, in.username) == 0);
    assert(strcmp(out.email, in.email) == 0);
    assert(sizeof buf == ROW_SIZE);

    printf("test_row OK (ROW_SIZE=%zu)\n", (size_t)sizeof buf);
    return 0;
}
