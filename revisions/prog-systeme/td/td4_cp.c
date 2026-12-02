#include <stdio.h>
#include <fcntl.h>    // open, O_RDONLY, O_WRONLY...
#include <unistd.h>   // read, write, close, access

#define TAILLE 4096

int main(int argc, char *argv[]) {
    // 1) Vérifier le nombre d'arguments
    if (argc != 3) {
        fprintf(stderr, "usage : %s source destination\n", argv[0]);
        return 1;
    }
    // 2) Le fichier source est-il lisible ?
    if (access(argv[1], R_OK) == -1) { perror(argv[1]); return 1; }

    // 3) Ouvrir la source en lecture
    int src = open(argv[1], O_RDONLY);
    if (src == -1) { perror("open source"); return 1; }

    // 4) Créer/vider la destination (droits rw-r--r-- = 0644)
    //    open échoue si le répertoire n'est pas accessible en écriture
    int dst = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst == -1) { perror("open destination"); close(src); return 1; }

    // 5) Boucle lire -> écrire jusqu'à la fin du fichier (read renvoie 0)
    char buf[TAILLE];
    ssize_t n;
    while ((n = read(src, buf, TAILLE)) > 0) {
        if (write(dst, buf, n) != n) { perror("write"); return 1; }
    }
    if (n == -1) perror("read");

    // 6) Toujours fermer
    close(src);
    close(dst);
    return 0;
}
