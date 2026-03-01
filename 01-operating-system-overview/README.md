# 01

```bash
cd ./01-operating-system-overview

# strace
strace ./hello.py
strace -o hello.log ./hello.py
```

## システムコールの確認
```bash
# go
go build hello.go
strace hello.go

# Python
strace ./hello.py

# C
gcc -o hello_c hello.c
strace ./hello.c

# shellscript
chmod +x hello.sh
./hello.sh
```

## ユーザモードとカーネルモードのそれぞれの実行時間計測
```bash
# Python
# ユーザモード
taskset -c 0 ./inf-loop.py &
sar -P 0 1 1
kill {pid}
# カーネルモード（システムコール）
taskset -c 0 ./syscall-inf-loop.py &
sar -P 0 1 1
```

## ライブラリの確認
```bash
# ライブラリのリンク確認
ldd /bin/echo
ldd /bin/cat
ldd /usr/bin/python3

# ビルドしたCについてのリンク確認
# 静的リンク、サイズ大
cc -static -o pause pause.c
ls -l pause
ldd pause

# 動的リンク、サイズ小
cc -o pause pause.c
ls -l pause
ldd pause
```
