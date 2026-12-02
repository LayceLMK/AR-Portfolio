#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();
    if (pid == 0) {                         // FILS : meurt tout de suite
        exit(0);
    }
    // PÈRE : vivant mais ne fait PAS wait() -> le fils reste zombie
    printf("Père : lance  ps aux | grep defunct  (fils %d)\n", pid);
    sleep(60);
    return 0;   // à la mort du père, init adopte le zombie et le "ramasse"
}
