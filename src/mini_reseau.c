// Trace du petit calcul 2 -> 2 -> 2 (valeurs de student-materials/toy_case.json)
// gcc -O2 -std=c11 -Wall -Wextra -o mini_reseau src/mini_reseau.c src/reseau.c -lm
#include <stdio.h>
#include <string.h>
#include "reseau.h"

int main(void) {
    const REEL x[2] = {1, 0}, d[2] = {1, 0};
    const REEL parametres[12] = {0.2, -0.1, -0.3, 0.4,  0.1, -0.2,    // W1, b1
                                 0.5, -0.6, -0.7, 0.8,  0.05, -0.05}; // W2, b2
    const REEL eta = 0.01;
    Reseau r;
    if (!creer_reseau(&r, 2, 2, 2)) return 1;
    memcpy(r.p, parametres, sizeof(parametres));

    aller(&r, x);
    REEL avant = perte(&r, d);
    printf("Aller   : caches  C0 = %.6f  C1 = %.6f\n", r.z[0], r.z[1]);
    printf("          sorties S0 = %.6f  S1 = %.6f  -> classe %d\n", r.s[0], r.s[1], predire(&r));
    printf("Erreur  : cibles %g et %g, perte L = %.6f\n", d[0], d[1], avant);

    retour(&r, d);
    printf("Retour  : delta S0 = %+.6f  S1 = %+.6f\n", r.ds[0], r.ds[1]);
    printf("          delta C0 = %+.6f  C1 = %+.6f   (negatif : doit monter)\n", r.dc[0], r.dc[1]);

    corriger(&r, x, eta);
    const char *noms[12] = {"W1[0][0]", "W1[0][1]", "W1[1][0]", "W1[1][1]", "b1[0]", "b1[1]",
                            "W2[0][0]", "W2[0][1]", "W2[1][0]", "W2[1][1]", "b2[0]", "b2[1]"};
    printf("Correction (eta = %g) :\n", eta);
    for (int k = 0; k < 12; k++) printf("          %-8s %+.6f -> %+.6f\n", noms[k], parametres[k], r.p[k]);

    aller(&r, x);
    printf("Apres   : S0 = %.6f  S1 = %.6f, perte L = %.6f (avant : %.6f)\n",
           r.s[0], r.s[1], perte(&r, d), avant);
    liberer_reseau(&r);
    return 0;
}
