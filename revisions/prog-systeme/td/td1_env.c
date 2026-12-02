#include <stdio.h>
#include <stdlib.h>   // getenv

extern char **environ;   // tableau de chaînes "NOM=valeur", terminé par NULL

int main(int argc, char *argv[]) {
    if (argc < 2) {                        // pas d'argument : on imite "env"
        for (char **p = environ; *p != NULL; p++)
            printf("%s\n", *p);
        return 0;
    }
    char *valeur = getenv(argv[1]);        // ex : ./monenv HOME
    if (valeur == NULL) {                  // la variable n'existe pas
        fprintf(stderr, "%s : variable inconnue\n", argv[1]);
        return 1;
    }
    printf("%s=%s\n", argv[1], valeur);
    return 0;
}
