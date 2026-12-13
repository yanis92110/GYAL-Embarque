// Chronomètre une prédiction (aller + argmax) : référence FP32 contre poids arrondis à 8/4/2 bits (par couche).
// Compilé et lancé par src/benchmark.py
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <time.h>
#include "mnist.h"
#include "poids.h"
#include "quantification.h"

#define NB_ENTREES 64 // images de validation, préparées avant le chronométrage
#define ECHAUFFEMENT 100
#define LOT_MIN_NS 100000000LL
#define K_MAX (1L << 24)

static REEL entrees[NB_ENTREES][PIXELS_IMAGE];

// K prédictions ; le checksum dépend de toutes les sorties, donc le calcul ne peut pas être supprimé
static long long lot(Reseau *r, long K, double *checksum) {
    struct timespec a, b;
    double somme = 0;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (long k = 0; k < K; k++) {
        aller(r, entrees[k % NB_ENTREES]);
        for (int i = 0; i < r->ns; i++) somme += r->s[i];
        somme += predire(r);
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    *checksum = somme;
    return (b.tv_sec - a.tv_sec) * 1000000000LL + (b.tv_nsec - a.tv_nsec);
}

int main(void) {
    const int bits[4] = {32, 8, 4, 2};
    Mnist m;
    Reseau r[4];
    double checksum;
    if (!charger_mnist(&m, "data/mnist/train-images-idx3-ubyte", "data/mnist/train-labels-idx1-ubyte", 60000)) return 1;
    for (int e = 0; e < NB_ENTREES; e++)
        for (int j = 0; j < PIXELS_IMAGE; j++)
            entrees[e][j] = (REEL)m.pixels[(size_t)(5000 + e) * PIXELS_IMAGE + j] / 255;
    liberer_mnist(&m);
    for (int v = 0; v < 4; v++) {
        if (!creer_reseau(&r[v], PIXELS_IMAGE, 100, 10) || !charger_poids(&r[v], "artifacts/poids_g42_eta0.3.bin")) return 1;
        if (bits[v] != 32) quantifier(&r[v], bits[v], ECHELLE_PAR_COUCHE);
        lot(&r[v], ECHAUFFEMENT, &checksum);
    }
    long K = 1; // doublé jusqu'à ce que le lot de référence dure au moins 100 ms
    while (K < K_MAX && lot(&r[0], K, &checksum) < LOT_MIN_NS) K *= 2;

    FILE *csv = fopen("experiments/benchmark.csv", "w");
    if (!csv) return 1;
    fprintf(csv, "variant_bits,campaign,pair,position,measured_bits,K,total_ns,checksum\n");
    for (int v = 1; v < 4; v++)
        for (int c = 1; c <= 3; c++)
            for (int p = 1; p <= 10; p++)
                for (int pos = 1; pos <= 2; pos++) { // ordre inversé à chaque paire
                    int i = ((p + pos) % 2 == 0) ? 0 : v;
                    long long ns = lot(&r[i], K, &checksum);
                    fprintf(csv, "%d,%d,%d,%d,%d,%ld,%lld,%.9g\n", bits[v], c, p, pos, bits[i], K, ns, checksum);
                }
    if (fclose(csv)) return 1;
    for (int v = 0; v < 4; v++) liberer_reseau(&r[v]);
    return 0;
}
