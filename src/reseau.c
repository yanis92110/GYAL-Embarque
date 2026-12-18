#include <math.h>
#include <stdlib.h>
#include "reseau.h"

int creer_reseau(Reseau *r, int ne, int nc, int ns) {
    r->ne = ne; r->nc = nc; r->ns = ns;
    r->nb = nc * ne + nc + ns * nc + ns;
    r->p = calloc((size_t)(r->nb + 2 * (nc + ns)), sizeof(REEL));
    if (!r->p) return 0;
    r->W1 = r->p;
    r->b1 = r->W1 + nc * ne;
    r->W2 = r->b1 + nc;
    r->b2 = r->W2 + ns * nc;
    r->z  = r->b2 + ns;
    r->s  = r->z + nc;
    r->dc = r->s + ns;
    r->ds = r->dc + nc;
    return 1;
}

void liberer_reseau(Reseau *r) {
    free(r->p);
    r->p = NULL;
}

REEL sigmoide(REEL u) {
    return (REEL)(1.0 / (1.0 + exp(-(double)u)));
}

// Temps 1, l'aller : entrées -> cachés -> sorties
void aller(Reseau *r, const REEL *x) {
    for (int h = 0; h < r->nc; h++) {
        REEL u = r->b1[h];
        for (int j = 0; j < r->ne; j++) u += r->W1[h * r->ne + j] * x[j];
        r->z[h] = sigmoide(u);
    }
    for (int i = 0; i < r->ns; i++) {
        REEL v = r->b2[i];
        for (int h = 0; h < r->nc; h++) v += r->W2[i * r->nc + h] * r->z[h];
        r->s[i] = sigmoide(v);
    }
}

// Perte d'un exemple : L = 1/2 somme (d - s)^2
REEL perte(const Reseau *r, const REEL *d) {
    REEL somme = 0;
    for (int i = 0; i < r->ns; i++) somme += (d[i] - r->s[i]) * (d[i] - r->s[i]);
    return somme / 2;
}

// Temps 2 et 3, l'erreur puis le retour. Aucun poids n'est modifié ici :
// tous les deltas sont donc calculés avec les anciens poids.
void retour(Reseau *r, const REEL *d) {
    for (int i = 0; i < r->ns; i++) {
        r->ds[i] = (r->s[i] - d[i]) * r->s[i] * (1 - r->s[i]);
    }
    for (int h = 0; h < r->nc; h++) {
        REEL demande = 0; // somme des demandes des sorties, à travers les poids
        for (int i = 0; i < r->ns; i++) demande += r->W2[i * r->nc + h] * r->ds[i];
        r->dc[h] = r->z[h] * (1 - r->z[h]) * demande;
    }
}

// Temps 4, la correction de tous les poids et biais
void corriger(Reseau *r, const REEL *x, REEL eta) {
    for (int i = 0; i < r->ns; i++) {
        for (int h = 0; h < r->nc; h++) r->W2[i * r->nc + h] -= eta * r->ds[i] * r->z[h];
        r->b2[i] -= eta * r->ds[i];
    }
    for (int h = 0; h < r->nc; h++) {
        for (int j = 0; j < r->ne; j++) r->W1[h * r->ne + j] -= eta * r->dc[h] * x[j];
        r->b1[h] -= eta * r->dc[h];
    }
}

// Argmax : plus petit indice en cas d'égalité
int predire(const Reseau *r) {
    int meilleur = 0;
    for (int i = 1; i < r->ns; i++) if (r->s[i] > r->s[meilleur]) meilleur = i;
    return meilleur;
}
