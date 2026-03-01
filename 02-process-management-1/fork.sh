#!/bin/bash

(
    echo "子プロセス: pid=$$, 親プロセスのpid=$PPID"
) &
child_pid=$!

echo "親プロセス: pid=$$, 子プロセスのpid=$child_pid"
wait

# ただし、サブシェル ( ) & の中では $$ が親シェルのPIDを返すというbashの仕様があるため、
# 子プロセスのPIDが親と同じ値になっています。
# 厳密に子自身のPIDを取得したい場合は /bin/bash -c 'echo $$' のように別プロセスを起動する必要があります。