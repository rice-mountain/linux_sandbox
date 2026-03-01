# 02

## fork()
```bash
# python
./fork.py

# go
go run fork.go

# c
gcc -o fork_c fork.c && ./fork_c

```

## execve()
```
# python
./fork-and-exec.py
```

## execve()で渡す実行ファイルの中身を確認
```bash
cc -o pause -no-pie pause.c
readelf -h pause
readelf -S pause
```