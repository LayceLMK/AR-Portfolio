#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

// ./montail 3 fichier.txt  -> affiche les 3 dernières lignes
int main(int argc, char *argv[]) {
    if (argc != 3) { fprintf(stderr, "usage : %s N fichier\n", argv[0]); return 1; }
    int N  = atoi(argv[1]);
    int fd = open(argv[2], O_RDONLY);
    if (fd == -1) { perror("open"); return 1; }

    off_t taille = lseek(fd, 0, SEEK_END);   // lseek renvoie la position = taille
    off_t pos = taille;
    int sauts = 0;
    char c;

    // On remonte depuis la fin en comptant les '\n'
    while (pos > 0) {
        pos--;
        lseek(fd, pos, SEEK_SET);
        read(fd, &c, 1);
        // le '\n' final du fichier ne compte pas
        if (c == '\n' && pos != taille - 1) {
            sauts++;
            if (sauts == N) { pos++; break; }  // on démarre après ce '\n'
        }
    }
    // On affiche de pos jusqu'à la fin
    lseek(fd, pos, SEEK_SET);
    char buf[1024]; ssize_t n;
    while ((n = read(fd, buf, sizeof(buf))) > 0)
        write(STDOUT_FILENO, buf, n);
    close(fd);
    return 0;
}
