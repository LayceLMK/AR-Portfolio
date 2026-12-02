#include <errno.h>
#include <limits.h>     /* LONG_MAX */
#include <unistd.h>     /* read, STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO */
#include "mini_lib.h"

/* Ex. 13 : le tampon d'affichage */
static char *buffer = NULL;   /* NULL tant qu'il n'a pas été réservé */
static size_t ind = 0;        /* nb de caractères en attente = 1re case libre */

/* Ex. 4 : écrire c dans les n premiers octets de dst */
void *mini_memset(void *dst, int c, size_t n)
{
    unsigned char *d = dst;                  /* la zone vue comme des octets */
    for (size_t i = 0; i < n; i++)
        d[i] = (unsigned char)c;
    return dst;
}

/* Ex. 14.2 : vider le tampon sur la sortie standard */
int mini_flush_stdout(void)
{
    if (buffer == NULL || ind == 0)
        return 0;                            /* rien à faire */
    int r = mini_write_all(STDOUT_FILENO, buffer, ind);
    ind = 0;                                 /* tampon de nouveau vide */
    return r == 0 ? 0 : -1;
}

/* Ex. 14 : ranger les caractères, write seulement si plein ou '\n' */
void mini_printf(const char *msg)
{
    if (buffer == NULL) {
        buffer = mini_calloc(1, BUF_SIZE);   /* 1er appel : réserver */
        if (buffer == NULL)
            return;                          /* impossible d'afficher */
    }
    for (size_t i = 0; msg[i] != '\0'; i++) {
        buffer[ind] = msg[i];
        ind++;
        if (ind == BUF_SIZE || msg[i] == '\n')
            mini_flush_stdout();
    }
}

/* Ex. 17-18 : lire au clavier, toujours terminer par '\0' */
ssize_t mini_scanf(char *buffer_user, size_t size_buffer)
{
    if (size_buffer == 0)                    /* pas même la place du '\0' */
        return -1;
    ssize_t n = read(STDIN_FILENO, buffer_user, size_buffer - 1);  /* garder 1 case */
    if (n == -1)
        return -1;
    buffer_user[n] = '\0';
    return n;
}

/* Ex. 20 : versions sûres */
size_t mini_strlen(const char *s)
{
    size_t n = 0;                            /* size_t : pas de limite à 2 milliards */
    while (s[n] != '\0')
        n++;
    return n;
}

int mini_strcmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' && *s1 == *s2) {      /* avancer tant que c'est égal */
        s1++;
        s2++;
    }
    /* unsigned char : sinon 'é' (code > 127) serait négatif */
    return (int)(unsigned char)*s1 - (int)(unsigned char)*s2;
}

int mini_strncmp(const char *s1, const char *s2, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        if (s1[i] != s2[i] || s1[i] == '\0')
            return (int)(unsigned char)s1[i] - (int)(unsigned char)s2[i];
    }
    return 0;                                /* n premiers caractères identiques */
}

void *mini_memcpy(void *dst, const void *src, size_t n)
{
    unsigned char *d = dst;
    const unsigned char *s = src;
    for (size_t i = 0; i < n; i++)
        d[i] = s[i];
    return dst;
}

size_t mini_strlcpy(char *dst, const char *src, size_t size)
{
    size_t n = mini_strlen(src);
    if (size == 0)
        return n;                            /* rien à copier */
    size_t a_copier = (n < size) ? n : size - 1;   /* tient ou coupe */
    mini_memcpy(dst, src, a_copier);
    dst[a_copier] = '\0';                    /* toujours terminée */
    return n;                                /* >= size : la chaîne a été coupée */
}

const char *mini_strstr(const char *meule, const char *aiguille)
{
    if (aiguille[0] == '\0')
        return meule;                        /* chaîne vide : trouvée au début */
    for (size_t i = 0; meule[i] != '\0'; i++) {
        size_t j = 0;
        while (aiguille[j] != '\0' && meule[i + j] == aiguille[j])
            j++;
        if (aiguille[j] == '\0')             /* toute l'aiguille correspond */
            return meule + i;
    }
    return NULL;
}

/* Ex. 21 : nombre -> chaîne. Retourne le nb de caractères, 0 si trop petit */
size_t mini_itoa(long valeur, char *buf, size_t taille)
{
    char tmp[24];                            /* chiffres à l'envers */
    size_t k = 0;
    int negatif = valeur < 0;
    /* valeur absolue en unsigned long : -LONG_MIN ne tient pas dans un long */
    unsigned long v = negatif ? 0UL - (unsigned long)valeur : (unsigned long)valeur;

    do {                                     /* do...while : 0 donne bien "0" */
        tmp[k++] = (char)('0' + v % 10);     /* dernier chiffre */
        v /= 10;
    } while (v != 0);
    if (negatif)
        tmp[k++] = '-';

    if (k + 1 > taille)                      /* + 1 pour le '\0' */
        return 0;
    for (size_t i = 0; i < k; i++)           /* recopier à l'endroit */
        buf[i] = tmp[k - 1 - i];
    buf[k] = '\0';
    return k;
}

/* Ex. 21 : chaîne -> nombre. 0 si correct, -1 sinon */
int mini_atoi(const char *s, long *resultat)
{
    size_t i = 0;
    int negatif = 0;
    if (s[0] == '-') {
        negatif = 1;
        i = 1;
    }
    if (s[i] == '\0')                        /* chaîne vide ou "-" tout seul */
        return -1;
    long nombre = 0;
    for (; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9')        /* "4x" refusé */
            return -1;
        int chiffre = s[i] - '0';
        if (nombre > (LONG_MAX - chiffre) / 10)   /* tester AVANT de multiplier */
            return -1;
        nombre = nombre * 10 + chiffre;
    }
    *resultat = negatif ? -nombre : nombre;
    return 0;
}

/* Ex. 22 : "message: erreur N" sur la sortie d'erreur, sans tampon */
void mini_perror(const char *message)
{
    int e = errno;                           /* sauver errno TOUT DE SUITE */
    char num[24];
    size_t lg = mini_itoa(e, num, sizeof num);
    mini_write_all(STDERR_FILENO, message, mini_strlen(message));
    mini_write_all(STDERR_FILENO, ": erreur ", 9);
    mini_write_all(STDERR_FILENO, num, lg);
    mini_write_all(STDERR_FILENO, "\n", 1);
}
