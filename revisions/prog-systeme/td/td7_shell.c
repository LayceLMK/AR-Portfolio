#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX 256

int main(void) {
    char ligne[MAX];
    char *args[MAX / 2];

    while (1) {
        printf("mini-shell> ");
        fflush(stdout);                        // afficher le prompt maintenant
        if (fgets(ligne, MAX, stdin) == NULL) break;   // Ctrl-D
        ligne[strcspn(ligne, "\n")] = '\0';    // enlever le '\n' final

        // Découper la ligne en mots : "ls -l /tmp" -> {"ls","-l","/tmp",NULL}
        int n = 0;
        char *mot = strtok(ligne, " ");
        while (mot != NULL) {
            args[n++] = mot;
            mot = strtok(NULL, " ");
        }
        args[n] = NULL;                        // exec exige un NULL final
        if (n == 0) continue;                  // ligne vide
        if (strcmp(args[0], "exit") == 0) break;

        pid_t pid = fork();
        if (pid == -1) { perror("fork"); continue; }
        if (pid == 0) {                        // FILS : devient la commande
            execvp(args[0], args);             // p = cherche dans le PATH
            perror(args[0]);                   // seulement si exec a échoué
            exit(127);
        }
        int status;                            // PÈRE : attend la fin
        waitpid(pid, &status, 0);
    }
    return 0;
}
