// Exercice 6 : afficher le contenu du fichier de l'i-noeud n
// Rappel du modèle : num_bloc[0] = NOMBRE de blocs,
//                    num_bloc[1..] = numéros des blocs
void print(int n) {
    int nb_blocs = table[n].num_bloc[0];
    int reste    = table[n].taille;          // octets qu'il reste à afficher

    for (int i = 1; i <= nb_blocs; i++) {
        int b = table[n].num_bloc[i];        // numéro du i-ème bloc
        int a_lire = (reste < TMAX) ? reste : TMAX;  // dernier bloc : pas plein
        for (int k = 0; k < a_lire; k++)
            putchar(blocs[b][k]);
        reste -= a_lire;
    }
}

// Exercice 7 : numéro d'i-noeud de "name" dans le répertoire d'i-noeud rep
// Un bloc de répertoire contient des lignes "nom numero\n"
int get_num_inode(int rep, char *name) {
    if (table[rep].type != 0) return -1;     // ce n'est pas un répertoire

    int nb_blocs = table[rep].num_bloc[0];
    for (int i = 1; i <= nb_blocs; i++) {
        char copie[TMAX + 1];
        strncpy(copie, blocs[table[rep].num_bloc[i]], TMAX);
        copie[TMAX] = '\0';                  // strtok modifie la chaîne : on copie

        char *ligne = strtok(copie, "\n");   // découpe ligne par ligne
        while (ligne != NULL) {
            char nom[TMAX]; int num;
            if (sscanf(ligne, "%s %d", nom, &num) == 2
                && strcmp(nom, name) == 0)
                return num;                  // trouvé !
            ligne = strtok(NULL, "\n");
        }
    }
    return -1;                               // pas trouvé
}
