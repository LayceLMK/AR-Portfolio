#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 3) { fprintf(stderr, "usage : %s f1 f2\n", argv[0]); return 2; }

    int f1 = open(argv[1], O_RDONLY);
    int f2 = open(argv[2], O_RDONLY);
    if (f1 == -1 || f2 == -1) { perror("open"); return 2; }

    char c1, c2;
    ssize_t n1, n2;
    do {
        n1 = read(f1, &c1, 1);           // 1 octet de chaque fichier
        n2 = read(f2, &c2, 1);
        if (n1 != n2 || (n1 == 1 && c1 != c2)) {
            printf("NOK\n");             // tailles ou contenus différents
            return 1;
        }
    } while (n1 == 1);                   // on s'arrête quand les deux sont finis

    printf("OK\n");
    close(f1); close(f2);
    return 0;
}
