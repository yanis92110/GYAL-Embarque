// Campagne de quantification : 3 graines, 32/8/4/2 bits, deux échelles, images propres et bruitées.
// gcc -O2 -std=c11 -Wall -Wextra -o quantize src/quantize.c src/quantification.c src/reseau.c src/mnist.c src/poids.c -lm
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mnist.h"
#include "poids.h"
#include "quantification.h"

#define NB_TEST 10000

static double reconnaissance(Reseau *r, const unsigned char *pixels, const unsigned char *labels) {
    int bons = 0;
    for (int k = 0; k < NB_TEST; k++) {
        REEL x[PIXELS_IMAGE];
        for (int j = 0; j < PIXELS_IMAGE; j++) x[j] = (REEL)pixels[(size_t)k * PIXELS_IMAGE + j] / 255;
        aller(r, x);
        bons += predire(r) == labels[k];
    }
    return 100.0 * bons / NB_TEST;
}

static void decrire(FILE *f, int graine, int bits, const char *mode, const char *couche, const REEL *w, int n) {
    int non_nuls = 0; // un nombre exact : un pourcentage arrondi masquait 2 poids sur 78 400
    REEL max = 0;
    for (int k = 0; k < n; k++) {
        non_nuls += w[k] != 0;
        if (fabs(w[k]) > max) max = (REEL)fabs(w[k]);
    }
    fprintf(f, "%d,%d,%s,%s,%.6f,%d,%d\n", graine, bits, mode, couche, max, non_nuls, n);
}

int main(void) {
    const int graines[3] = {42, 43, 44}, niveaux[4] = {32, 8, 4, 2};
    const char *modes[2] = {"global", "layer"};
    Mnist m;
    Reseau r;
    if (!charger_mnist(&m, "data/mnist/t10k-images-idx3-ubyte", "data/mnist/t10k-labels-idx1-ubyte", NB_TEST)) return 1;
    if (!creer_reseau(&r, PIXELS_IMAGE, 100, 10)) return 1;
    size_t taille = (size_t)NB_TEST * PIXELS_IMAGE;
    unsigned char *bruitees = malloc(taille);
    FILE *csv = fopen("experiments/quantification.csv", "w");
    FILE *stats = fopen("experiments/quantification_poids.csv", "w");
    if (!bruitees || !csv || !stats) return 1;
    memcpy(bruitees, m.pixels, taille);
    bruiter_mnist(bruitees, NB_TEST, 2026);
    fprintf(csv, "seed,bits,scale_mode,acc_clean,acc_noisy,n\n");
    fprintf(stats, "seed,bits,scale_mode,layer,max_abs,nonzero,n\n");

    for (int g = 0; g < 3; g++) {
        for (int b = 0; b < 4; b++) {
            for (int e = 0; e < (niveaux[b] == 32 ? 1 : 2); e++) { // 32 bits : une seule référence
                const char *mode = niveaux[b] == 32 ? "reference" : modes[e];
                char chemin[64];
                snprintf(chemin, sizeof(chemin), "artifacts/poids_g%d_eta0.3.bin", graines[g]);
                if (!charger_poids(&r, chemin)) return 1; // on repart toujours des poids d'origine
                if (niveaux[b] != 32) quantifier(&r, niveaux[b], e ? ECHELLE_PAR_COUCHE : ECHELLE_GLOBALE);
                double propre = reconnaissance(&r, m.pixels, m.labels);
                double bruit = reconnaissance(&r, bruitees, m.labels);
                printf("graine %d  %2d bits  %-9s  propre %6.2f %%  bruit %6.2f %%\n", graines[g], niveaux[b], mode, propre, bruit);
                fprintf(csv, "%d,%d,%s,%.2f,%.2f,%d\n", graines[g], niveaux[b], mode, propre, bruit, NB_TEST);
                decrire(stats, graines[g], niveaux[b], mode, "W1", r.W1, r.nc * r.ne);
                decrire(stats, graines[g], niveaux[b], mode, "W2", r.W2, r.ns * r.nc);
            }
        }
    }
    if (fclose(csv) || fclose(stats)) return 1;
    free(bruitees);
    liberer_reseau(&r);
    liberer_mnist(&m);
    return 0;
}
