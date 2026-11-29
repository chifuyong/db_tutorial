# L29 的 Makefile —— mini-db（多文件工程）
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0 \
           -D_POSIX_C_SOURCE=200809L -Iinclude \
           -MMD -MP

SRC     := src/main.c src/repl.c src/row.c src/pager.c src/table.c
OBJ     := $(SRC:.c=.o)
DEPS    := $(OBJ:.o=.d)
BIN     := minidb.out

.PHONY: all run test inspect clean

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEPS)

# 单元测试：Row 序列化 round-trip
tests/test_row.out: tests/test_row.c src/row.o
	$(CC) $(CFLAGS) tests/test_row.c src/row.o -o $@

# 端到端测试：插入/查询/重复键/持久化
test: $(BIN) tests/test_row.out
	@echo "===== unit: test_row ====="
	./tests/test_row.out
	@echo "===== cli: test_cli ====="
	sh tests/test_cli.sh

run: $(BIN)
	./$(BIN) test.db

inspect: $(BIN)
	@echo "==================== 构建产物 ===================="
	ls -l $(BIN) src/*.o
	@echo "==================== 布局常量 ===================="
	@printf '.constants\n.exit\n' | ./$(BIN) inspect.db | LC_ALL=C grep -E 'ROW_SIZE|PAGE_SIZE|ROWS_PER_PAGE|TABLE_MAX_PAGES'
	@rm -f inspect.db
	@echo "==================== 示例会话 ===================="
	@printf 'insert 1 alice alice@example.com\ninsert 2 bob bob@example.com\nselect\n.exit\n' | ./$(BIN) inspect.db
	@rm -f inspect.db

clean:
	rm -f $(OBJ) $(DEPS) tests/*.out $(BIN) *.db *.db.out *.db.out2
