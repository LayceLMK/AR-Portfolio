#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

extern char **environ;

// ./lance /bin/ls -l /tmp
int main(int argc, char *argv[]) {
    if (argc < 2) { fprintf(stderr, "usage : %s /chemin/cmd [args]\n", argv[0]); return 1; }

    // argv+1 = {"/bin/ls", "-l", "/tmp", NULL} : déjà terminé par NULL !
    execve(argv[1], argv + 1, environ);

    // On n'arrive ICI que si execve a ÉCHOUÉ
    // (en cas de succès, le code du programme est remplacé)
    perror("execve");
    return 1;
}
