#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();
    if (pid == 0) {                         // FILS
        printf("Fils : mon père est %d\n", getppid());
        sleep(3);                           // pendant ce temps le père meurt
        printf("Fils : maintenant mon père est %d (adopté)\n", getppid());
        exit(0);                            // -> 1 (init) ou un "subreaper"
    }
    printf("Père %d : je quitte sans attendre\n", getpid());
    exit(0);                                // le père meurt AVANT le fils
}
