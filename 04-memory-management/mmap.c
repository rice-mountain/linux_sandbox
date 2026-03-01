#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>

#define ALLOC_SIZE (1024 * 1024 * 1024)

static void show_maps(pid_t pid) {
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "cat /proc/%d/maps", pid);
    system(cmd);
}

int main(void) {
    pid_t pid = getpid();

    printf("*** 新規メモリ領域獲得前のメモリマップ ***\n");
    show_maps(pid);

    // mmap()システムコールの呼び出しによって1GBのメモリ領域を獲得
    void *data = mmap(NULL, ALLOC_SIZE, PROT_READ | PROT_WRITE,
                      MAP_ANON | MAP_PRIVATE, -1, 0);
    if (data == MAP_FAILED) {
        perror("mmap()に失敗しました");
        exit(EXIT_FAILURE);
    }

    printf("\n");
    printf("*** 新規メモリ領域: アドレス = %p, サイズ = 0x%x ***\n",
           data, ALLOC_SIZE);
    printf("\n");

    printf("*** 新規メモリ領域獲得後のメモリマップ ***\n");
    show_maps(pid);

    return 0;
}
