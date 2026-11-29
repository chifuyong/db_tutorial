/*
 * main.c —— mini-db 的入口：REPL 循环
 *
 * 用法：
 *   ./minidb.out <数据库文件>
 *   minidb > insert 1 alice alice@example.com
 *   minidb > select
 *   minidb > .exit
 */

#include <stdio.h>
#include "repl.h"
#include "table.h"

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s <database-file>\n", argv[0]);
        return 1;
    }

    Table *table = table_open(argv[1]);
    if (table == NULL) {
        return 1;
    }

    InputBuffer *input_buffer = new_input_buffer();
    if (input_buffer == NULL) {
        table_close(table);
        return 1;
    }

    for (;;) {
        printf("minidb > ");
        fflush(stdout);

        read_input(input_buffer);
        if (input_buffer->buffer[0] == '\0') {
            continue;
        }

        if (input_buffer->buffer[0] == '.') {
            switch (do_meta_command(input_buffer, table)) {
                case META_COMMAND_SUCCESS:
                    continue;
                case META_COMMAND_UNRECOGNIZED_COMMAND:
                    printf("Unrecognized command '%s'\n", input_buffer->buffer);
                    continue;
            }
        }

        Statement statement;
        switch (prepare_statement(input_buffer, &statement)) {
            case PREPARE_SUCCESS:
                break;
            case PREPARE_NEGATIVE_ID:
                printf("ID must be positive.\n");
                continue;
            case PREPARE_SYNTAX_ERROR:
                printf("Syntax error.\n");
                continue;
            case PREPARE_UNRECOGNIZED_STATEMENT:
                printf("Unrecognized keyword '%s'.\n", input_buffer->buffer);
                continue;
        }

        switch (execute_statement(&statement, table)) {
            case EXECUTE_SUCCESS:
                printf("Executed.\n");
                break;
            case EXECUTE_DUPLICATE_KEY:
                printf("Error: duplicate key.\n");
                break;
            case EXECUTE_TABLE_FULL:
                printf("Error: table full.\n");
                break;
        }
    }
}
