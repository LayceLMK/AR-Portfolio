/*
 * ===== HUB COURS & RÉVISIONS — DONNÉES =====
 *
 * C'est le SEUL fichier à modifier pour ajouter une matière ou une fiche.
 *
 * Ajouter une fiche dans une matière existante :
 *   copie une ligne { titre: ..., url: ..., type: ..., date: ... } dans "ressources"
 *   et change les valeurs. N'oublie pas la virgule entre deux fiches.
 *
 * Champs d'une ressource :
 *   titre : le nom affiché
 *   url   : le lien : une page du site (ex: "revisions/prog-systeme.html"), un PDF dans assets/pdf/ ou un autre site
 *   type  : "fiche" (fiche de révision), "interactif" (page avec quiz/exos),
 *           "td" (TD / exercices corrigés), "oral" (préparation d'oral), "pdf"
 *   date  : date de création ou de mise à jour, format AAAA-MM-JJ
 *
 * Champs d'une matière :
 *   id     : identifiant court, sans espace ni accent (sert aux filtres)
 *   nom    : nom affiché
 *   icone  : nom d'une icône Boxicons (https://boxicons.com, ex: "bx-chip")
 *   examen : (facultatif) date du prochain examen, format AAAA-MM-JJ
 */

window.COURS_DATA = {
    formation: "INSA Centre Val de Loire — Sécurité et Technologies Informatiques",
    annee: "2026-2027",

    matieres: [
        {
            id: "prog-systeme",
            nom: "Programmation Système",
            icone: "bx-terminal",
            examen: "2026-12-03",
            ressources: [
                { titre: "Révisions Prog Système — sujet TP 1 Mini-GLIBC corrigé, cours, TD 1 à 8, man et QCM", url: "revisions/prog-systeme.html", type: "interactif", date: "2026-12-02" },
                { titre: "Code du TP 1 Mini-GLIBC (mini_lib complète et programmes d'essai)", url: "https://github.com/LayceLMK/AR-Portfolio/tree/main/revisions/prog-systeme/tp1-mini-lib", type: "td", date: "2026-12-02" },
                { titre: "Codes commentés des TD 1 à 8", url: "https://github.com/LayceLMK/AR-Portfolio/tree/main/revisions/prog-systeme/td", type: "td", date: "2026-12-02" }
            ]
        },
        {
            id: "python",
            nom: "Python",
            icone: "bx-code-alt",
            examen: "2026-12-15",
            ressources: [
                { titre: "Révisions Python — 19 leçons, exercices de TD corrigés, 286 questions de QCM en anglais et examens blancs à points négatifs", url: "revisions/python.html", type: "interactif", date: "2026-12-08" }
            ]
        }
    ]
}
