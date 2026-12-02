#include "mini_lib.h"
int main(void)
{
    mini_printf("ligne 1\n");
    mini_printf("ligne 2\n");
    mini_printf("sans retour a la ligne, ");
    mini_printf("suite de la ligne");
    mini_printf("\n");
    mini_printf("fin sans retour");
    mini_exit(0);
    return 0;
}
