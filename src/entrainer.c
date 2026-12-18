// Entraîne le réseau 784 -> 100 -> 10 sur MNIST (images train 0-4999, validation 5000-5999).
// Le fichier de test n'est jamais ouvert ici.
// gcc -O2 -std=c11 -Wall -Wextra -o entrainer src/entrainer.c src/reseau.c src/mnist.c src/poids.c -lm
// Usage : ./entrainer graine eta
#define _POSIX_C_SOURCE 200809L
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mnist.h"
#include "poids.h"

#define NB_TRAIN 5000
#define NB_VALID 1000
#define EPOQUES 5

// Générateur xorshift32 : même suite sur toutes les machines, contrairement à rand()
static uint32_t etat;
static uint32_t hasard(void) {
    etat ^= etat << 13;
    etat ^= etat >> 17;
    etat ^= etat << 5;
    return etat;
}

// Poids uniformes entre -1/racine(n) et +1/racine(n), n = nombre d'entrées de la couche ; biais à zéro
static void initialiser(Reseau *r) {
    REEL m1 = 1 / sqrtf(r->ne), m2 = 1 / sqrtf(r->nc);
    for (int k = 0; k < r->nc * r->ne; k++) r->W1[k] = m1 * (REEL)(2.0 * hasard() / UINT32_MAX - 1.0);
    for (int k = 0; k < r->ns * r->nc; k++) r->W2[k] = m2 * (REEL)(2.0 * hasard() / UINT32_MAX - 1.0);
    memset(r->b1, 0, r->nc * sizeof(REEL));
    memset(r->b2, 0, r->ns * sizeof(REEL));
}

// Pixels divisés par 255 et cible : 1 pour le bon chiffre, 0 ailleurs
static void preparer(const Mnist *m, int indice, REEL *x, REEL *d) {
    const unsigned char *image = m->pixels + (size_t)indice * PIXELS_IMAGE;
    for (int j = 0; j < PIXELS_IMAGE; j++) x[j] = (REEL)image[j] / 255;
    for (int i = 0; i < 10; i++) d[i] = (i == m->labels[indice]);
}

// Perte moyenne et taux de reconnaissance, à poids figés
static void evaluer(Reseau *r, const Mnist *m, int debut, int n, double *L, double *taux) {
    REEL x[PIXELS_IMAGE], d[10];
    int bons = 0;
    *L = 0;
    for (int k = debut; k < debut + n; k++) {
        preparer(m, k, x, d);
        aller(r, x);
        *L += perte(r, d);
        bons += predire(r) == m->labels[k];
    }
    *L /= n;
    *taux = 100.0 * bons / n;
}

static double secondes(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + 1e-9 * (double)t.tv_nsec;
}

int main(int argc, char **argv) {
    if (argc != 3 || atoi(argv[1]) <= 0 || atof(argv[2]) <= 0) {
        printf("Usage : %s graine eta\n", argv[0]);
        return 1;
    }
    int graine = atoi(argv[1]);
    double eta = atof(argv[2]);
    Mnist m;
    Reseau r;
    if (!charger_mnist(&m, "data/mnist/train-images-idx3-ubyte", "data/mnist/train-labels-idx1-ubyte", 60000)) return 1;
    if (!creer_reseau(&r, PIXELS_IMAGE, 100, 10)) return 1;
    etat = (uint32_t)graine;
    initialiser(&r);

    char chemin_csv[128], chemin_poids[128];
    snprintf(chemin_csv, sizeof(chemin_csv), "experiments/mnist_g%d_eta%g.csv", graine, eta);
    snprintf(chemin_poids, sizeof(chemin_poids), "artifacts/poids_g%d_eta%g.bin", graine, eta);
    FILE *csv = fopen(chemin_csv, "w");
    if (!csv) {
        printf("Erreur : impossible d'ecrire %s\n", chemin_csv);
        return 1;
    }
    fprintf(csv, "graine,eta,epoque,perte_train,taux_train,perte_valid,taux_valid,duree_apprentissage_s\n");

    int ordre[NB_TRAIN], meilleure = -1;
    double meilleure_perte = INFINITY;
    for (int k = 0; k < NB_TRAIN; k++) ordre[k] = k;

    for (int epoque = 0; epoque <= EPOQUES; epoque++) { // époque 0 : avant apprentissage
        double duree = 0;
        if (epoque > 0) {
            for (int k = NB_TRAIN - 1; k > 0; k--) { // mélange de Fisher-Yates
                int autre = (int)(hasard() % (uint32_t)(k + 1));
                int tmp = ordre[k]; ordre[k] = ordre[autre]; ordre[autre] = tmp;
            }
            double debut = secondes();
            for (int k = 0; k < NB_TRAIN; k++) {
                REEL x[PIXELS_IMAGE], d[10];
                preparer(&m, ordre[k], x, d);
                aller(&r, x);
                retour(&r, d);
                corriger(&r, x, (REEL)eta);
            }
            duree = secondes() - debut;
        }
        double Lt, tt, Lv, tv;
        evaluer(&r, &m, 0, NB_TRAIN, &Lt, &tt);
        evaluer(&r, &m, NB_TRAIN, NB_VALID, &Lv, &tv);
        printf("graine %d eta %g epoque %d : train L=%.4f %.2f %% | valid L=%.4f %.2f %% | %.2f s\n",
               graine, eta, epoque, Lt, tt, Lv, tv, duree);
        fprintf(csv, "%d,%g,%d,%.6f,%.2f,%.6f,%.2f,%.3f\n", graine, eta, epoque, Lt, tt, Lv, tv, duree);
        if (!isfinite(Lt) || !isfinite(Lv)) return 1;
        if (epoque > 0 && Lv < meilleure_perte) { // on garde les poids de plus faible perte de validation
            meilleure_perte = Lv;
            meilleure = epoque;
            if (!sauver_poids(&r, chemin_poids)) return 1;
        }
    }
    fclose(csv);
    printf("--> Poids de l'epoque %d gardes dans %s\n", meilleure, chemin_poids);
    liberer_reseau(&r);
    liberer_mnist(&m);
    return 0;
}
