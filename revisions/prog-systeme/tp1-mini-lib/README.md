# TP 1 – Mini-GLIBC (Programmation Système, INSA CVL)

Réécriture de `calloc`, `free`, `printf`, `strlen`, `fopen`, `fread`, `fwrite`…
en n'utilisant que les appels système `sbrk`, `write`, `read`, `open`, `close`, `lseek` et `_exit`.

- `src/mini_lib/mini_memory.c` : mémoire (liste chaînée de zones, first fit, protection contre les dépassements)
- `src/mini_lib/mini_string.c` : affichage tamponné et fonctions de chaînes sûres
- `src/mini_lib/mini_io.c` : fichiers avec tampons de lecture et d'écriture
- `src/mini_lib/mini_lib.h` : en-tête reconstitué d'après le sujet

Compilation testée avec `-std=c11 -D_DEFAULT_SOURCE -Wall -Wextra -Werror` et `-fsanitize=address,undefined`.
