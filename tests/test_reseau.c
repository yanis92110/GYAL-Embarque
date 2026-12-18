// gcc -O2 -std=c11 -Wall -Wextra -DREEL=double -Isrc -o /tmp/test_reseau tests/test_reseau.c src/reseau.c -lm
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "reseau.h"

static int echecs = 0;
static void verifier(int condition, const char *nom) {
    printf("%s : %s\n", condition ? "ok   " : "ECHEC", nom);
    if (!condition) echecs++;
}

// Effet réel d'une correction, comparé à la dérivée numérique de la perte.
// Même tolérance que student-materials/gradient_check.py.
static int gradients_ok(Reseau *r, const REEL *x, const REEL *d) {
    const REEL h = 1e-5, eta = 0.01;
    size_t taille = (size_t)r->nb * sizeof(REEL);
    REEL *depart = malloc(taille), *apres = malloc(taille);
    if (!depart || !apres) exit(1);
    memcpy(depart, r->p, taille);
    aller(r, x); retour(r, d); corriger(r, x, eta);
    memcpy(apres, r->p, taille);
    memcpy(r->p, depart, taille);

    int ok = 1;
    for (int k = 0; k < r->nb; k++) {
        r->p[k] = depart[k] + h; aller(r, x); REEL plus = perte(r, d);
        r->p[k] = depart[k] - h; aller(r, x); REEL moins = perte(r, d);
        r->p[k] = depart[k];
        REEL numerique = (plus - moins) / (2 * h);
        REEL applique = (depart[k] - apres[k]) / eta;
        if (fabs(numerique - applique) > 1e-6 + 1e-3 * fmax(fabs(numerique), fabs(applique))) ok = 0;
    }
    free(depart); free(apres);
    return ok;
}

int main(void) {
    const REEL x[2] = {1, 0}, d[2] = {1, 0};
    const REEL p[12] = {0.2, -0.1, -0.3, 0.4, 0.1, -0.2, 0.5, -0.6, -0.7, 0.8, 0.05, -0.05};
    Reseau r;
    if (!creer_reseau(&r, 2, 2, 2)) return 1;
    memcpy(r.p, p, sizeof(p));

    verifier(sigmoide(0) == 0.5 && sigmoide(-1000) == 0 && sigmoide(1000) == 1, "sigmoide : 0, tres negatif, tres positif");
    aller(&r, x);
    verifier(fabs(r.z[0] - 0.574) < 5e-4 && fabs(r.z[1] - 0.378) < 5e-4, "caches calcules a la main");
    verifier(fabs(r.s[0] - 0.528) < 5e-4 && fabs(r.s[1] - 0.463) < 1e-3, "sorties calculees a la main");
    verifier(predire(&r) == 0, "classe predite : 0");
    retour(&r, d);
    verifier(memcmp(r.p, p, sizeof(p)) == 0, "le retour ne modifie aucun poids");
    verifier(r.ds[0] < 0 && r.ds[1] > 0 && r.dc[0] < 0 && r.dc[1] > 0, "sens : S0 et C0 montent, S1 et C1 descendent");
    verifier(gradients_ok(&r, x, d), "12 gradients du mini-reseau (2-2-2)");
    r.s[0] = r.s[1] = 0.5;
    verifier(predire(&r) == 0, "egalite : plus petit indice");
    liberer_reseau(&r);

    // Tailles toutes différentes : une inversion lignes/colonnes serait visible
    const REEL x5[5] = {0.3, 0, 1, 0.7, 0.1}, d3[3] = {0, 0, 1};
    if (!creer_reseau(&r, 5, 4, 3)) return 1;
    srand(7);
    for (int k = 0; k < r.nb; k++) r.p[k] = 2.0 * rand() / RAND_MAX - 1.0;
    verifier(gradients_ok(&r, x5, d3), "39 gradients d'un reseau 5-4-3");
    liberer_reseau(&r);

    if (!creer_reseau(&r, 784, 100, 10)) return 1;
    verifier(r.nb == 79510, "784-100-10 : 79 510 parametres");
    liberer_reseau(&r);

    printf("%s\n", echecs ? "DES TESTS ECHOUENT" : "Tous les tests passent");
    return echecs != 0;
}
