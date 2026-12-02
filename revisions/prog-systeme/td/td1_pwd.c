#include <stdio.h>
#include <pwd.h>      // struct passwd, getpwnam

int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "usage : %s login\n", argv[0]); return 1; }

    struct passwd *u = getpwnam(argv[1]);  // cherche le compte par son nom
    if (u == NULL) { printf("Utilisateur inconnu\n"); return 1; }

    printf("Nom     : %s\n", u->pw_name);
    printf("UID/GID : %d / %d\n", (int)u->pw_uid, (int)u->pw_gid);
    printf("Infos   : %s\n", u->pw_gecos);
    printf("Home    : %s\n", u->pw_dir);
    printf("Shell   : %s\n", u->pw_shell);
    return 0;
}
