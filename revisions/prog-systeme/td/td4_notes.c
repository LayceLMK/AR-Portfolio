#include <stdio.h>
#include <stdlib.h>   // atoi
#include <string.h>   // strncpy
#include <fcntl.h>
#include <unistd.h>

// Un enregistrement = taille FIXE -> on peut sauter directement au n-ième
typedef struct {
    char nom[20];
    int  note;
} Entree;

int main(int argc, char *argv[]) {
    if (argc == 3) {                         // ./notes Alice 15  -> AJOUT
        Entree e;
        memset(&e, 0, sizeof(e));            // tout à zéro (nom propre)
        strncpy(e.nom, argv[1], 19);         // 19 max + '\0'
        e.note = atoi(argv[2]);

        int fd = open("note.dat", O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (fd == -1) { perror("open"); return 1; }
        write(fd, &e, sizeof(e));            // on écrit la struct brute
        close(fd);
    }
    else if (argc == 2) {                    // ./notes 2  -> LECTURE entrée n°2
        int num = atoi(argv[1]);
        int fd = open("note.dat", O_RDONLY);
        if (fd == -1) { perror("open"); return 1; }

        // On se place au début de l'entrée num (numérotée à partir de 0)
        lseek(fd, num * sizeof(Entree), SEEK_SET);

        Entree e;
        if (read(fd, &e, sizeof(e)) != sizeof(e)) {
            fprintf(stderr, "Entrée %d inexistante\n", num);
            return 1;
        }
        printf("%s : %d\n", e.nom, e.note);
        close(fd);
    }
    return 0;
}
