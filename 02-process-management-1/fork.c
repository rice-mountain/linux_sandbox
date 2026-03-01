#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
	pid_t ret = fork();
	if (ret == 0) {
		printf("子プロセス: pid=%d, 親プロセスのpid=%d\n", getpid(), getppid());
		exit(0);
	} else if (ret > 0) {
		printf("親プロセス: pid=%d, 子プロセスのpid=%d\n", getpid(), ret);
		exit(0);
	}

	return 1;
}
