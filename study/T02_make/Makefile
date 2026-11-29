# T02 的 Makefile —— 多文件工程化
#
# 演示：变量、模式规则、自动依赖(-MMD -MP)、条件、info、并行
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0
CFLAGS  += -MMD -MP        # 自动生成 .d 依赖文件

SRC     := calc.c util.c
OBJ     := $(SRC:.c=.o)
DEPS    := $(OBJ:.o=.d)
TARGET  := calc

# 通过 MODE=release 切换优化选项：make MODE=release
MODE    ?= debug
ifeq ($(MODE),release)
CFLAGS  := -std=c11 -O2 -DNDEBUG -MMD -MP
endif

.PHONY: all run info clean

all: $(TARGET)

# 链接：$^ = 所有依赖，$@ = 目标
$(TARGET): $(OBJ)
	$(CC) $^ -o $@

# 模式规则：任意 .c -> .o；$< = 第一个依赖
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 自动依赖：每个 .o 旁边生成 .d，记录它 include 了哪些头文件
-include $(DEPS)

run: $(TARGET)
	./$(TARGET)

# 打印当前变量，方便排查
info:
	@echo "MODE  = $(MODE)"
	@echo "CC    = $(CC)"
	@echo "CFLAGS= $(CFLAGS)"
	@echo "SRC   = $(SRC)"
	@echo "OBJ   = $(OBJ)"
	@echo "DEPS  = $(DEPS)"

clean:
	rm -f $(OBJ) $(DEPS) $(TARGET)
