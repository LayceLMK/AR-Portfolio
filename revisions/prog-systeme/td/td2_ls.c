#include <stdio.h>
#include <string.h>
#include <dirent.h>     // opendir, readdir, closedir
#include <sys/stat.h>   // lstat, S_ISDIR...

// Affiche type + droits comme "ls -l" : ex. drwxr-xr-x
void affiche_droits(mode_t m) {
    char type = '?';
    if      (S_ISREG(m))  type = '-';   // fichier ordinaire
    else if (S_ISDIR(m))  type = 'd';   // répertoire
    else if (S_ISLNK(m))  type = 'l';   // lien symbolique (lstat seulement !)
    else if (S_ISCHR(m))  type = 'c';   // périphérique caractère
    else if (S_ISBLK(m))  type = 'b';   // périphérique bloc
    else if (S_ISFIFO(m)) type = 'p';   // tube nommé
    else if (S_ISSOCK(m)) type = 's';   // socket

    // m & S_IRUSR est NON NUL si le bit "lecture propriétaire" est à 1
    printf("%c%c%c%c%c%c%c%c%c%c", type,
           m & S_IRUSR ? 'r' : '-', m & S_IWUSR ? 'w' : '-', m & S_IXUSR ? 'x' : '-',
           m & S_IRGRP ? 'r' : '-', m & S_IWGRP ? 'w' : '-', m & S_IXGRP ? 'x' : '-',
           m & S_IROTH ? 'r' : '-', m & S_IWOTH ? 'w' : '-', m & S_IXOTH ? 'x' : '-');
}

// Parcours RÉCURSIF d'un répertoire (comme ls -lR)
void parcours(const char *chemin) {
    DIR *d = opendir(chemin);              // 1) ouvrir le répertoire
    if (d == NULL) { perror(chemin); return; }

    struct dirent *e;
    while ((e = readdir(d)) != NULL) {     // 2) une entrée à chaque appel
        // ignorer "." et ".." sinon boucle infinie !
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0)
            continue;

        char complet[4096];                // 3) construire "chemin/nom"
        snprintf(complet, sizeof(complet), "%s/%s", chemin, e->d_name);

        struct stat st;
        if (lstat(complet, &st) == -1) { perror(complet); continue; }

        affiche_droits(st.st_mode);
        printf(" %8ld %s\n", (long)st.st_size, complet);

        if (S_ISDIR(st.st_mode))           // 4) sous-répertoire -> on descend
            parcours(complet);
    }
    closedir(d);                           // 5) toujours fermer
}

int main(int argc, char *argv[]) {
    parcours(argc > 1 ? argv[1] : ".");
    return 0;
}
