// Sans argument : tests de l'arrondi. Avec un fichier d'images brutes : écrit leur version bruitée sur stdout.
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "quantification.h"

static int echecs = 0;
static void verifier(int condition, const char *nom) {
    printf("%s : %s\n", condition ? "ok   " : "ECHEC", nom);
    if (!condition) echecs++;
}

// Réseau 2-2-1 : W1 a 4 poids (max 1), W2 a 2 poids (max 4)
static void remplir(Reseau *r) {
    const REEL p[9] = {0.8, 0.5, -0.5, -1,  0.3, -0.3,  4, 0.2,  0.7};
    memcpy(r->p, p, sizeof(p));
}

int main(int argc, char **argv) {
    if (argc > 1) {
        static unsigned char pixels[10000 * 784];
        FILE *f = fopen(argv[1], "rb");
        if (!f || fread(pixels, 1, sizeof(pixels), f) != sizeof(pixels)) return 1;
        fclose(f);
        bruiter_mnist(pixels, 10000, 2026);
        return fwrite(pixels, 1, sizeof(pixels), stdout) != sizeof(pixels);
    }
    Reseau r;
    if (!creer_reseau(&r, 2, 2, 1)) return 1;

    remplir(&r); quantifier(&r, 2, ECHELLE_PAR_COUCHE);
    verifier(r.W1[0] == 1 && r.W1[3] == -1, "2 bits par couche : 0,8 devient 1");
    verifier(r.W1[1] == 1 && r.W1[2] == -1, "a mi-distance, on s'eloigne de zero");
    verifier(r.W2[0] == 4 && r.W2[1] == 0, "W2 a sa propre echelle");
    verifier(r.b1[0] == (REEL)0.3 && r.b1[1] == (REEL)-0.3 && r.b2[0] == (REEL)0.7, "biais inchanges");

    remplir(&r); quantifier(&r, 2, ECHELLE_GLOBALE);
    verifier(r.W1[0] == 0 && r.W1[1] == 0 && r.W1[2] == 0 && r.W1[3] == 0, "2 bits global : W1 entierement a zero");

    remplir(&r); quantifier(&r, 8, ECHELLE_PAR_COUCHE);
    verifier(fabs(r.W1[0] - 102.0 / 127) < 1e-6, "8 bits : 0,8 devient 102/127");

    memset(r.p, 0, (size_t)r.nb * sizeof(REEL)); quantifier(&r, 4, ECHELLE_PAR_COUCHE);
    verifier(r.W1[0] == 0 && r.W2[0] == 0, "poids tous nuls : pas de division par zero");
    liberer_reseau(&r);
    return echecs != 0;
}
