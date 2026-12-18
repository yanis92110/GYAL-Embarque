// Lit des images sur l'entrée standard (784 entiers de 0 à 255 chacune) et
// affiche les dix sorties puis le chiffre prédit, une ligne par image.
// Usage : ./inference poids.bin [copie.bin]   (copie : poids relus puis réécrits)
#include <stdio.h>
#include "poids.h"

int main(int argc, char **argv) {
    Reseau r;
    REEL x[784];
    if (argc < 2 || !creer_reseau(&r, 784, 100, 10) || !charger_poids(&r, argv[1])) return 1;
    if (argc > 2 && !sauver_poids(&r, argv[2])) return 1;
    int p, j = 0;
    while (scanf("%d", &p) == 1) {
        if (p < 0 || p > 255) return 1;
        x[j++] = (REEL)p / 255;
        if (j == 784) {
            aller(&r, x);
            for (int i = 0; i < 10; i++) printf("%.9g ", r.s[i]);
            printf("%d\n", predire(&r));
            j = 0;
        }
    }
    liberer_reseau(&r);
    return j != 0; // image incomplète : erreur
}
