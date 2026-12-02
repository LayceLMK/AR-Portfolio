#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>     // fork, getpid, getppid, sleep
#include <sys/wait.h>   // wait, WIFEXITED, WEXITSTATUS

int main(void) {
    printf("[%d] Je vais engendrer\n", getpid());

    fflush(stdout);              // vider le tampon AVANT fork (voir pièges)
    pid_t pid = fork();          // à partir d'ici : 2 processus exécutent la suite

    if (pid == -1) {             // échec (trop de processus...)
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) {              // ===== FILS : fork a renvoyé 0 =====
        printf("[%d] Fils, mon père est %d\n", getpid(), getppid());
        sleep(2);
        exit(7);                 // code de retour choisi : 7
    }
    // ===== PÈRE : fork a renvoyé le PID du fils =====
    printf("[%d] Père, mon fils est %d\n", getpid(), pid);

    int status;
    pid_t fini = wait(&status);  // bloque jusqu'à la fin d'UN fils
    if (WIFEXITED(status))       // terminé normalement (exit / return) ?
        printf("[%d] Fils %d fini, code = %d\n",
               getpid(), fini, WEXITSTATUS(status));   // -> 7
    else
        printf("Fils terminé anormalement (signal)\n");
    return 0;
}
