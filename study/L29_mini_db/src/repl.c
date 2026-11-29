/*
 * repl.c —— 读取输入、解析语句、执行元命令
 */

#include "repl.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

InputBuffer *new_input_buffer(void)
{
    InputBuffer *b = malloc(sizeof *b);
    if (b == NULL) {
        return NULL;
    }
    b->buffer = NULL;
    b->buffer_length = 0;
    b->input_length = 0;
    return b;
}

void read_input(InputBuffer *input_buffer)
{
    ssize_t n = getline(&input_buffer->buffer, &input_buffer->buffer_length, stdin);
    if (n <= 0) {
        printf("\n");
        exit(EXIT_SUCCESS);   /* EOF / Ctrl-D */
    }

    /* 去掉行尾的 \n 或 \r */
    while (n > 0 &&
           (input_buffer->buffer[n - 1] == '\n' ||
            input_buffer->buffer[n - 1] == '\r')) {
        input_buffer->buffer[--n] = '\0';
    }
    input_buffer->input_length = n;
}

void close_input_buffer(InputBuffer *input_buffer)
{
    free(input_buffer->buffer);
    free(input_buffer);
}

MetaCommandResult do_meta_command(InputBuffer *input_buffer, Table *table)
{
    if (strcmp(input_buffer->buffer, ".exit") == 0) {
        table_close(table);
        exit(EXIT_SUCCESS);
    }
    if (strcmp(input_buffer->buffer, ".help") == 0) {
        printf("Commands:\n");
        printf("  insert <id> <username> <email>\n");
        printf("  select\n");
        printf("  .constants   show layout constants\n");
        printf("  .dump        same as select\n");
        printf("  .help        show this help\n");
        printf("  .exit        quit\n");
        return META_COMMAND_SUCCESS;
    }
    if (strcmp(input_buffer->buffer, ".constants") == 0) {
        printf("ROW_SIZE       = %zu\n", (size_t)ROW_SIZE);
        printf("PAGE_SIZE      = %d\n", PAGE_SIZE);
        printf("ROWS_PER_PAGE  = %zu\n", (size_t)ROWS_PER_PAGE);
        printf("TABLE_MAX_PAGES= %d\n", TABLE_MAX_PAGES);
        return META_COMMAND_SUCCESS;
    }
    if (strcmp(input_buffer->buffer, ".dump") == 0) {
        table_select_all(table);
        return META_COMMAND_SUCCESS;
    }
    return META_COMMAND_UNRECOGNIZED_COMMAND;
}

PrepareResult prepare_statement(InputBuffer *input_buffer, Statement *statement)
{
    if (strncmp(input_buffer->buffer, "insert", 6) == 0) {
        statement->type = STATEMENT_INSERT;

        int id = 0;
        char username[USERNAME_MAX + 1] = {0};
        char email[EMAIL_MAX + 1] = {0};

        int args = sscanf(input_buffer->buffer,
                          "insert %d %32s %64s", &id, username, email);
        if (args < 3) {
            return PREPARE_SYNTAX_ERROR;
        }
        if (id < 0) {
            return PREPARE_NEGATIVE_ID;
        }

        statement->row_to_insert.id = (uint32_t)id;
        snprintf(statement->row_to_insert.username,
                 sizeof statement->row_to_insert.username, "%s", username);
        snprintf(statement->row_to_insert.email,
                 sizeof statement->row_to_insert.email, "%s", email);
        return PREPARE_SUCCESS;
    }

    if (strcmp(input_buffer->buffer, "select") == 0) {
        statement->type = STATEMENT_SELECT;
        return PREPARE_SUCCESS;
    }

    return PREPARE_UNRECOGNIZED_STATEMENT;
}

ExecuteResult execute_statement(Statement *statement, Table *table)
{
    switch (statement->type) {
        case STATEMENT_INSERT: {
            int rc = table_insert(table, &statement->row_to_insert);
            if (rc == TABLE_DUPLICATE) {
                return EXECUTE_DUPLICATE_KEY;
            }
            if (rc == TABLE_FULL) {
                return EXECUTE_TABLE_FULL;
            }
            return EXECUTE_SUCCESS;
        }
        case STATEMENT_SELECT:
            table_select_all(table);
            return EXECUTE_SUCCESS;
    }
    return EXECUTE_SUCCESS;
}
