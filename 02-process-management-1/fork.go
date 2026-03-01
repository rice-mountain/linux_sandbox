package main

import (
	"fmt"
	"os"
	"syscall"
)

func main() {
	ret, _, err := syscall.RawSyscall(syscall.SYS_FORK, 0, 0, 0)
	if err != 0 {
		fmt.Fprintln(os.Stderr, "fork failed:", err)
		os.Exit(1)
	}

	if ret == 0 {
		fmt.Printf("子プロセス: pid=%d, 親プロセスのpid=%d\n", os.Getpid(), os.Getppid())
	} else {
		fmt.Printf("親プロセス: pid=%d, 子プロセスのpid=%d\n", os.Getpid(), ret)
	}
}
