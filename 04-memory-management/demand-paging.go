package main

import (
	"bufio"
	"fmt"
	"log"
	"os"
	"syscall"
	"time"
)

const (
	ALLOC_SIZE  = 100 * 1024 * 1024
	ACCESS_UNIT = 10 * 1024 * 1024
	PAGE_SIZE   = 4096
)

func showMessage(msg string) {
	fmt.Printf("%s: %s\n", time.Now().Format("15:04:05"), msg)
}

func main() {
	reader := bufio.NewReader(os.Stdin)

	showMessage("新規メモリ領域獲得前。Enterキーを押すと100MiBの新規メモリ領域を獲得します: ")
	reader.ReadString('\n')

	// mmap()システムコールの呼び出しによって100MiBのメモリ領域を獲得
	memregion, err := syscall.Mmap(-1, 0, ALLOC_SIZE, syscall.PROT_READ|syscall.PROT_WRITE,
		syscall.MAP_ANON|syscall.MAP_PRIVATE)
	if err != nil {
		log.Fatal("mmap()に失敗しました: ", err)
	}

	showMessage("新規メモリ領域を獲得しました。Enterキーを押すと1秒に10MiBづつ、合計100MiBの新規メモリ領域にアクセスします: ")
	reader.ReadString('\n')

	for i := 0; i < ALLOC_SIZE; i += PAGE_SIZE {
		memregion[i] = 0
		if i%ACCESS_UNIT == 0 && i != 0 {
			showMessage(fmt.Sprintf("%d MiBアクセスしました", i/(1024*1024)))
			time.Sleep(1 * time.Second)
		}
	}

	showMessage("新規獲得したメモリ領域のすべてのアクセスしました。Enterキーを押すと終了します: ")
	reader.ReadString('\n')

	syscall.Munmap(memregion)
}
