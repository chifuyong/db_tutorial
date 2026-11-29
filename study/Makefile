# study/ 顶层 Makefile —— 统一调度各节课的示例
#
# 常用命令：
#   make                  # 构建全部课程示例（等价 make all）
#   make L03_compile      # 只构建某一课
#   make inspect-L03_compile  # 打印该课的关键 inspect 输出（反汇编/节区等）
#   make clean            # 清理全部编译产物
#   make list             # 列出所有课程目录
#
# 每个课程目录都自带一个 Makefile，这里只是“递归进去调用”。

# 课程目录（新增课程时在这里登记）
LESSONS := \
	L01_hello \
	L02_preprocess \
	L03_compile \
	L04_object \
	L05_link \
	L06_dynamic \
	L07_multifile \
	L08_memory_layout \
	L09_integers \
	L10_floats \
	L11_chars \
	L12_conversions \
	L13_bitops \
	L14_control \
	L15_functions \
	L16_stack_frame \
	L17_recursion \
	L18_pointers \
	L19_array_ptr \
	L20_ptr_advanced \
	L21_matrix \
	L22_struct_layout \
	L23_union_bitfield \
	L24_storage \
	L25_heap \
	L26_mem_debug \
	L27_fileio \
	L28_xmacro \
	L29_mini_db \
	T01_gcc \
	T02_make \
	T03_gdb_basic \
	T04_gdb_advanced \
	T05_core \
	T06_sanitizer \
	T07_binutils \
	T08_runtime

# 默认目标：构建全部
.PHONY: all clean list $(LESSONS) help

all:
	@for d in $(LESSONS); do \
		echo "====> 构建 $$d"; \
		$(MAKE) -C $$d || exit 1; \
	done

# 单独构建某一课：make L01_hello
$(LESSONS):
	$(MAKE) -C $@

# 清理全部
clean:
	@for d in $(LESSONS); do \
		$(MAKE) -C $$d clean; \
	done

# 列出课程
list:
	@for d in $(LESSONS); do echo $$d; done

# 打印某一课的关键 inspect 输出：make inspect-L04_object
inspect-%:
	$(MAKE) -C $* inspect

help:
	@echo "make                 构建全部"
	@echo "make <课程目录>      构建单课，例如 make L01_hello"
	@echo "make inspect-<课程>  打印单课 inspect 输出，例如 make inspect-L04_object"
	@echo "make list            列出课程"
	@echo "make clean           清理"
