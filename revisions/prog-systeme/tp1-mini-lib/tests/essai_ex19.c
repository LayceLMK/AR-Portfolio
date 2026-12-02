#include <stdio.h>
/* Ex. 19 : BROUILLONS, à mettre dans tests/main.c au-dessus de main.
   Ils marchent, mais ont les défauts étudiés à l'exercice 20. */
int essai_strlen(char *s)
{
    int i = 0;
    while (s[i] != '\0')            /* avancer jusqu'au '\0' */
        i++;
    return i;                       /* nb de caractères avant '\0' */
}

int essai_strcpy(char *s, char *d)  /* copie s DANS d */
{
    int i = 0;
    while (s[i] != '\0') {
        d[i] = s[i];
        i++;
    }
    d[i] = '\0';                    /* ne pas oublier le '\0' */
    return i;                       /* nb de caractères copiés */
}

int essai_strcmp(char *s1, char *s2)
{
    int i = 0;
    while (s1[i] != '\0' && s1[i] == s2[i])   /* égaux et pas fini */
        i++;
    return s1[i] - s2[i];           /* 0 si identiques */
}
int main(void)
{
    char t[20];
    printf("longueur : %d\n", essai_strlen("bonjour"));       /* 7 */
    essai_strcpy("bonjour", t);
    printf("copie : %s\n", t);                                 /* bonjour */
    printf("abc/abc : %d\n", essai_strcmp("abc", "abc"));      /* 0 */
    printf("abc/abd : %d\n", essai_strcmp("abc", "abd"));      /* négatif */
    return 0;
}
