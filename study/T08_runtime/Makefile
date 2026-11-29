# T08 的 Makefile —— 运行时观察与性能
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run ldd lddebug strace preload prof cov perf inspect clean

all: io_demo.out libpreload.so

io_demo.out: io_demo.c
	$(CC) $(CFLAGS) $< -o $@

# -pg：gprof 需要的插桩；-O0 让热点更明显
io_demo_pg.out: io_demo.c
	$(CC) $(CFLAGS) -pg $< -o $@

# --coverage：gcov 覆盖率（先编译成 .o，再链接，便于 gcov 找到 .gcno）
io_demo_cov.o: io_demo.c
	$(CC) $(CFLAGS) --coverage -c $< -o $@

io_demo_cov.out: io_demo_cov.o
	$(CC) --coverage $< -o $@

libpreload.so: preload.c
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@

run: io_demo.out
	./io_demo.out

ldd: io_demo.out
	@LC_ALL=C ldd io_demo.out

lddebug: io_demo.out
	@LD_DEBUG=libs ./io_demo.out 2>&1 | head -20

strace: io_demo.out
	@strace -c ./io_demo.out 2>&1 | head -20

preload: io_demo.out libpreload.so
	@echo "== 正常 =="; ./io_demo.out | tail -1
	@echo "== LD_PRELOAD =="; LD_PRELOAD=./libpreload.so ./io_demo.out | tail -1

prof: io_demo_pg.out
	./io_demo_pg.out >/dev/null
	@gprof ./io_demo_pg.out gmon.out | head -20

cov: io_demo_cov.out
	./io_demo_cov.out >/dev/null
	@gcov -b io_demo_cov.o | head -6
	@echo "== io_demo.c.gcov 片段 =="
	@sed -n '10,30p' io_demo.c.gcov

# perf 在容器里常受 perf_event_paranoid 限制，这里只做 best-effort
perf: io_demo.out
	-@perf stat ./io_demo.out 2>&1 | head -12

inspect: run ldd lddebug strace preload prof cov
	@echo "==================== perf（可能受限）===================="
	-$(MAKE) --no-print-directory perf

clean:
	rm -f *.out *.o *.so *.i *.s *.a gmon.out *.gcda *.gcno *.gcov t08_demo.txt
