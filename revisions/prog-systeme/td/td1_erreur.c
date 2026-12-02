#include <stdio.h>    // printf, fprintf, perror
#include <string.h>   // strerror
#include <errno.h>    // la variable globale errno
#include <unistd.h>   // write

int main(void) {
    // 42 n'est pas un descripteur ouvert -> l'appel système échoue
    ssize_t ret = write(42, "hello\n", 6);

    if (ret == -1) {                 // -1 = échec, errno a été rempli
        int e = errno;               // on SAUVE errno tout de suite :
                                     // le prochain appel peut l'écraser
        perror("write");             // -> write: Bad file descriptor

        // Équivalent "fait main" : strerror traduit le code en texte
        fprintf(stderr, "Mon perror : %s (errno=%d)\n", strerror(e), e);
        return 1;
    }
    return 0;
}
