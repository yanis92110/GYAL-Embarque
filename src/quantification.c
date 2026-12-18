#include <math.h>
#include <stddef.h>
#include "quantification.h"

static REEL plus_grand(const REEL *w, int n) {
    REEL max = 0;
    for (int k = 0; k < n; k++) if (fabs(w[k]) > max) max = (REEL)fabs(w[k]);
    return max;
}

// q = borne(arrondi(w/s), -Q, Q) puis w = s*q, avec s = max/Q et Q = 2^(bits-1) - 1
static void arrondir(REEL *w, int n, REEL max, int bits) {
    int Q = (1 << (bits - 1)) - 1;
    REEL s = max > 0 ? max / Q : 1;
    for (int k = 0; k < n; k++) {
        double q = round((double)w[k] / s); // à mi-distance, round() s'éloigne de zéro
        if (q > Q) q = Q;
        if (q < -Q) q = -Q;
        w[k] = (REEL)(s * q);
    }
}

void quantifier(Reseau *r, int bits, ModeEchelle mode) {
    int n1 = r->nc * r->ne, n2 = r->ns * r->nc;
    REEL max1 = plus_grand(r->W1, n1), max2 = plus_grand(r->W2, n2);
    if (mode == ECHELLE_GLOBALE) max1 = max2 = max1 > max2 ? max1 : max2;
    arrondir(r->W1, n1, max1, bits);
    arrondir(r->W2, n2, max2, bits);
}

void bruiter_mnist(unsigned char *pixels, int n, uint32_t etat) {
    for (int r = 0; r < n; r++) {
        int ids[784];
        for (int j = 0; j < 784; j++) ids[j] = j;
        for (int j = 0; j < 78; j++) {
            etat ^= etat << 13;
            etat ^= etat >> 17;
            etat ^= etat << 5;
            int k = j + (int)(etat % (uint32_t)(784 - j));
            int tmp = ids[j]; ids[j] = ids[k]; ids[k] = tmp;
            unsigned char *p = pixels + (size_t)r * 784 + ids[j];
            *p = (unsigned char)(255 - *p);
        }
    }
}
