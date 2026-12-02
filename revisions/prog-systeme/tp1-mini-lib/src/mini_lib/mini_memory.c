#include <errno.h>      /* errno, ENOMEM */
#include <stdint.h>     /* intptr_t, SIZE_MAX */
#include <unistd.h>     /* sbrk */
#include "mini_lib.h"

/* Ex. 6 : la "fiche" d'une zone donnée à l'utilisateur */
struct malloc_element {
    void *zone;                          /* adresse donnée à l'utilisateur   */
    size_t size;                         /* taille de la zone, en octets     */
    int status;                          /* 0 = libre, 1 = utilisée          */
    struct malloc_element *next_malloc;  /* fiche suivante (NULL = fin)      */
};

/* Ex. 7 : début de la liste des fiches (vide au départ) */
static struct malloc_element *malloc_list = NULL;

/* Ex. 11.4 (facultatif) : arrondir n au multiple de 16 supérieur.
   Retourne 0 si l'arrondi dépasserait SIZE_MAX. */
static size_t arrondi(size_t n)
{
    if (n > SIZE_MAX - 15)
        return 0;
    return (n + 15) / 16 * 16;           /* ex : 100 -> 112 */
}

void *mini_calloc(size_t size_element, size_t number_element)
{
    /* Ex. 11.1 : rien à réserver (et évite la division par 0 juste après) */
    if (size_element == 0 || number_element == 0)
        return NULL;
    /* Ex. 11.1 : la multiplication déborderait -> on refuse AVANT de la faire */
    if (number_element > SIZE_MAX / size_element) {
        errno = ENOMEM;
        return NULL;
    }
    size_t taille = arrondi(size_element * number_element);   /* Ex. 3.1 */
    size_t entete = arrondi(sizeof(struct malloc_element));
    if (taille == 0) {
        errno = ENOMEM;
        return NULL;
    }

    /* Ex. 9 : d'abord chercher une zone LIBRE assez grande (first fit) */
    for (struct malloc_element *e = malloc_list; e != NULL; e = e->next_malloc) {
        if (e->status == 0 && e->size >= taille) {
            e->status = 1;
            mini_memset(e->zone, 0, e->size);    /* toute la zone remise à 0 */
            return e->zone;                      /* pas de sbrk */
        }
    }

    /* Ex. 11.2 : l'addition fiche + zone déborderait-elle ? */
    if (taille > SIZE_MAX - entete) {
        errno = ENOMEM;
        return NULL;
    }

    /* Ex. 7.3a : UN seul sbrk pour la fiche ET la zone, l'une derrière l'autre */
    void *p = sbrk((intptr_t)(entete + taille));
    if (p == (void *)-1) {                       /* Ex. 3.3 : échec = (void *)-1, pas NULL */
        errno = ENOMEM;
        return NULL;
    }

    struct malloc_element *e = p;                /* Ex. 7.3b : le début est la fiche   */
    e->zone = (char *)p + entete;                /* Ex. 7.3c : la zone juste après     */
    e->size = taille;                            /* Ex. 7.3d */
    e->status = 1;
    e->next_malloc = NULL;
    mini_memset(e->zone, 0, taille);             /* Ex. 7.3e : e->zone, PAS p !        */

    /* Ex. 7.4 : accrocher la fiche à la FIN de la liste */
    if (malloc_list == NULL) {
        malloc_list = e;                         /* liste vide : première fiche */
    } else {
        struct malloc_element *cur = malloc_list;
        while (cur->next_malloc != NULL)         /* s'arrêter SUR la dernière */
            cur = cur->next_malloc;
        cur->next_malloc = e;
    }
    return e->zone;                              /* Ex. 7.3g */
}

void mini_free(void *ptr)
{
    if (ptr == NULL)                             /* Ex. 8.1 : comme free(NULL) */
        return;
    for (struct malloc_element *e = malloc_list; e != NULL; e = e->next_malloc) {
        if (e->zone == ptr) {                    /* Ex. 8.2-8.3 : trouvée */
            mini_memset(e->zone, 0, e->size);    /* Ex. 8b : effacer (mot de passe...) */
            e->status = 0;
            return;
        }
    }
    /* Ex. 8.4 : adresse inconnue -> on ne touche à rien */
}
