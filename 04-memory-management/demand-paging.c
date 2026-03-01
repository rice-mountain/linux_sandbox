#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>

#define ALLOC_SIZE  (100 * 1024 * 1024)
#define ACCESS_UNIT (10 * 1024 * 1024)
#define PAGE_SIZE   4096

static void show_message(const char *msg) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    printf("%02d:%02d:%02d: %s\n", tm->tm_hour, tm->tm_min, tm->tm_sec, msg);
    fflush(stdout);
}

int main(void) {
    show_message("新規メモリ領域獲得前。Enterキーを押すと100MiBの新規メモリ領域を獲得します: ");
    getchar();

    // mmap()システムコールの呼び出しによって100MiBのメモリ領域を獲得
    char *memregion = mmap(NULL, ALLOC_SIZE, PROT_READ | PROT_WRITE,
                           MAP_ANON | MAP_PRIVATE, -1, 0);
    if (memregion == MAP_FAILED) {
        perror("mmap()に失敗しました");
        exit(EXIT_FAILURE);
    }

    show_message("新規メモリ領域を獲得しました。Enterキーを押すと1秒に10MiBづつ、合計100MiBの新規メモリ領域にアクセスします: ");
    getchar();

    for (int i = 0; i < ALLOC_SIZE; i += PAGE_SIZE) {
        memregion[i] = 0;
        if (i % ACCESS_UNIT == 0 && i != 0) {
            char msg[64];
            snprintf(msg, sizeof(msg), "%d MiBアクセスしました", i / (1024 * 1024));
            show_message(msg);
            sleep(1);
        }
    }

    show_message("新規獲得したメモリ領域のすべてのアクセスしました。Enterキーを押すと終了します: ");
    getchar();

    munmap(memregion, ALLOC_SIZE);
    return 0;
}
