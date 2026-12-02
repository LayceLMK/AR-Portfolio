#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>   // mmap, munmap
#include <sys/stat.h>   // fstat

int main(void) {
    // O_RDWR obligatoire pour PROT_WRITE + MAP_SHARED
    int fd = open("test.dat", O_RDWR);
    if (fd == -1) { perror("open"); exit(1); }

    struct stat st;
    fstat(fd, &st);                       // taille réelle du fichier

    char *adr = mmap(NULL, st.st_size,    // NULL : le noyau choisit l'adresse
                     PROT_READ | PROT_WRITE,
                     MAP_SHARED,          // modifs répercutées DANS le fichier
                     fd, 0);              // à partir de l'octet 0
    if (adr == MAP_FAILED) { perror("mmap"); exit(2); }

    printf("Avant : %.*s\n", (int)st.st_size, adr);
    adr[1] = 'e';                         // on écrit en mémoire...
    printf("Après : %.*s\n", (int)st.st_size, adr);
    // ... et le fichier test.dat est modifié lui aussi !

    munmap(adr, st.st_size);
    close(fd);
    return 0;
}
