# linux-in-practice-2nd

「Linuxのしくみ 増補改訂版」の実験コードです

# 実験プログラム実行環境の作成

お手元のUbuntu 20.04環境で本書の実験プログラムを実行する際は、以下のコマンドを実行して必要パッケージのインストールおよびユーザ設定をしてください。

```console
$ sudo apt update && sudo apt install binutils build-essential golang sysstat python3-matplotlib python3-pil fonts-takao fio qemu-kvm virt-manager libvirt-clients virtinst jq docker.io containerd libvirt-daemon-system
$ sudo adduser `id -un` libvirt
$ sudo adduser `id -un` libvirt-qemu
$ sudo adduser `id -un` kvm
```

# Command 
## sar
```bash
# CPU0 のデータを、1秒ごとに1回だけ採取
sar -P 0 1 1
```

## taskset
```bash
# CPU0 で、./inf-loop.py を バックグラウンドで実行する
taskset -c 0 ./inf-loop.py &
```

## ps
```bash
ps aux
ps aux --no-header | wc -l
```