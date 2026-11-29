#!/bin/sh
# tests/test_cli.sh —— 端到端测试：插入 / 查询 / 重复键 / 持久化 / 多页
set -e

BIN=./minidb.out
DB=test_cli.db
DB2=test_cli_multi.db
OUT1="$DB.out1"
OUT2="$DB.out2"
OUT3="$DB2.out3"

rm -f "$DB" "$DB2" "$OUT1" "$OUT2" "$OUT3"

# ---- 第一次会话：插入两条、插入重复键、查询 ----
printf 'insert 1 alice alice@example.com\ninsert 2 bob bob@example.com\ninsert 1 dup x@y\nselect\n.exit\n' \
    > /tmp/minidb_input1.txt

"$BIN" "$DB" < /tmp/minidb_input1.txt > "$OUT1"

grep -q '(1, alice, alice@example.com)' "$OUT1"
grep -q '(2, bob, bob@example.com)' "$OUT1"
grep -q 'duplicate key' "$OUT1"

# ---- 第二次会话：重新打开同一个库，验证持久化 ----
printf 'select\n.exit\n' > /tmp/minidb_input2.txt
"$BIN" "$DB" < /tmp/minidb_input2.txt > "$OUT2"

grep -q '(1, alice, alice@example.com)' "$OUT2"
grep -q '(2, bob, bob@example.com)' "$OUT2"

# ---- 多页：插入 45 条（每页 40 条 -> 需要 2 页） ----
i=1
: > /tmp/minidb_input3.txt
while [ "$i" -le 45 ]; do
    echo "insert $i user$i user$i@example.com" >> /tmp/minidb_input3.txt
    i=$((i + 1))
done
printf 'select\n.exit\n' >> /tmp/minidb_input3.txt

"$BIN" "$DB2" < /tmp/minidb_input3.txt > "$OUT3"

rows=$(grep -c 'user' "$OUT3")
[ "$rows" -eq 45 ]
size=$(wc -c < "$DB2")
[ "$size" -eq 8192 ]   # 2 页 * 4096

rm -f "$DB" "$DB2" "$OUT1" "$OUT2" "$OUT3" \
      /tmp/minidb_input1.txt /tmp/minidb_input2.txt /tmp/minidb_input3.txt
echo "test_cli OK"
