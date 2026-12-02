/* tests/main.c : essais de l'exercice 10, étape 5 */
#include <stdio.h>
#include "mini_lib.h"

int main(void)
{
    char *a = mini_calloc(1, 100);
    char *b = mini_calloc(1, 100);
    printf("a = %p\nb = %p\n", (void *)a, (void *)b);
    mini_free(a);
    char *c = mini_calloc(1, 50);          /* prédiction : c == a */
    printf("c = %p\n", (void *)c);

    mini_free(b);
    char *d = mini_calloc(1, 100);         /* prédiction : d == b */
    printf("d = %p (b = %p)\n", (void *)d, (void *)b);

    char *e = mini_calloc(1, 200);         /* prédiction : nouvelle adresse */
    printf("e = %p\n", (void *)e);

    mini_free(NULL);                       /* prédiction : rien */
    mini_free(c);
    mini_free(c);                          /* double free : rien de visible */
    printf("fin des essais\n");
    fflush(stdout);   /* vider le tampon de printf : _exit ne le fait pas ! */
    mini_exit(0);
}
