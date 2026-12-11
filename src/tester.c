// Évaluation finale sur les 10 000 images de test, poids figés.
// gcc -O2 -std=c11 -Wall -Wextra -o tester src/tester.c src/reseau.c src/mnist.c src/poids.c -lm && ./tester
#include <stdio.h>
#include "mnist.h"
#include "poids.h"

#define NB_TEST 10000

int main(void) {
    const int graines[3] = {42, 43, 44};
    Mnist m;
    Reseau r;
    if (!charger_mnist(&m, "data/mnist/t10k-images-idx3-ubyte", "data/mnist/t10k-labels-idx1-ubyte", NB_TEST)) return 1;
    if (!creer_reseau(&r, PIXELS_IMAGE, 100, 10)) return 1;
    FILE *csv = fopen("experiments/test_mnist.csv", "w");
    FILE *exemples = fopen("experiments/exemples_test_g42.csv", "w"); // les dix premières images, sans tri
    if (!csv || !exemples) return 1;
    fprintf(csv, "graine,eta,bons,n,taux_pct,perte\n");
    fprintf(exemples, "indice,reel,predit,score\n");

    for (int g = 0; g < 3; g++) {
        char chemin[64];
        snprintf(chemin, sizeof(chemin), "artifacts/poids_g%d_eta0.3.bin", graines[g]);
        if (!charger_poids(&r, chemin)) return 1;
        int bons = 0;
        double L = 0;
        for (int k = 0; k < NB_TEST; k++) {
            REEL x[PIXELS_IMAGE], d[10];
            for (int j = 0; j < PIXELS_IMAGE; j++) x[j] = (REEL)m.pixels[(size_t)k * PIXELS_IMAGE + j] / 255;
            for (int i = 0; i < 10; i++) d[i] = (i == m.labels[k]);
            aller(&r, x);
            int y = predire(&r);
            bons += y == m.labels[k];
            L += perte(&r, d);
            if (g == 0 && k < 10) {
                printf("image %d : reel %d, predit %d (score %.3f)\n", k, m.labels[k], y, r.s[y]);
                fprintf(exemples, "%d,%d,%d,%.4f\n", k, m.labels[k], y, r.s[y]);
            }
        }
        printf("graine %d : %d/%d = %.2f %%, perte %.4f\n", graines[g], bons, NB_TEST, 100.0 * bons / NB_TEST, L / NB_TEST);
        fprintf(csv, "%d,0.3,%d,%d,%.2f,%.6f\n", graines[g], bons, NB_TEST, 100.0 * bons / NB_TEST, L / NB_TEST);
    }
    if (fclose(csv) || fclose(exemples)) return 1;
    liberer_reseau(&r);
    liberer_mnist(&m);
    return 0;
}
