/* tests/main.c : vérification de l'exercice 25
   avant : echo "bonjour le monde" > essai.txt */
#include <stdio.h>
#include "mini_lib.h"

int main(void)
{
    MYFILE *f = mini_fopen("essai.txt", 'r');
    if (f == NULL) {
        mini_perror("essai.txt");
        fflush(stdout);
        mini_exit(1);
    }
    char t[8];
    ssize_t n = mini_fread(t, 1, 7, f);    /* 7 octets */
    if (n < 0) {
        mini_perror("mini_fread");
        fflush(stdout);
        mini_exit(1);
    }
    t[n] = '\0';
    printf("%s\n", t);                     /* bonjour */

    char u[4];
    n = mini_fread(u, 1, 3, f);            /* 3 de plus : la suite */
    if (n < 0) {
        fflush(stdout);
        mini_exit(1);
    }
    u[n] = '\0';
    printf("[%s]\n", u);                   /* [ le] */
    fflush(stdout);   /* vider le tampon de printf : _exit ne le fait pas ! */
    mini_exit(0);
}
