#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "td5_lock.h"

int main(void) {
    // Créer templock1 : rw-r--r--
    int fd = creat("templock1", S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) { perror("creat"); exit(1); }
    write(fd, "ab", 2);

    // Verrou BLOQUANT en écriture sur l'octet 0
    if (writew_lock(fd, 0, SEEK_SET, 1) == -1) perror("writew_lock");
    printf("lockfile : verrou posé sur l'octet 0, je dors 30 s\n");
    sleep(30);
    // Le verrou est libéré automatiquement à la fin du processus
    return 0;
}
