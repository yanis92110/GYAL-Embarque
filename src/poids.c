#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "poids.h"

static const char SIGNATURE[8] = {'I', 'N', 'E', 'M', 'M', 'L', 'P', '1'};

// Octet par octet : le résultat ne dépend pas de la machine
static int lire_u32(FILE *f, uint32_t *v) {
    unsigned char o[4];
    if (fread(o, 1, 4, f) != 4) return 0;
    *v = (uint32_t)o[0] | (uint32_t)o[1] << 8 | (uint32_t)o[2] << 16 | (uint32_t)o[3] << 24;
    return 1;
}

static int ecrire_u32(FILE *f, uint32_t v) {
    unsigned char o[4] = {(unsigned char)v, (unsigned char)(v >> 8), (unsigned char)(v >> 16), (unsigned char)(v >> 24)};
    return fwrite(o, 1, 4, f) == 4;
}

int charger_poids(Reseau *r, const char *chemin) {
    FILE *f = fopen(chemin, "rb");
    if (!f) {
        printf("Erreur : impossible d'ouvrir %s\n", chemin);
        return 0;
    }
    char signature[8];
    uint32_t ne, nc, ns, bits;
    int ok = fread(signature, 1, 8, f) == 8 && memcmp(signature, SIGNATURE, 8) == 0
          && lire_u32(f, &ne) && lire_u32(f, &nc) && lire_u32(f, &ns)
          && ne == (uint32_t)r->ne && nc == (uint32_t)r->nc && ns == (uint32_t)r->ns;
    for (int k = 0; ok && k < r->nb; k++) {
        float v;
        ok = lire_u32(f, &bits);
        if (!ok) break;
        memcpy(&v, &bits, 4);
        ok = isfinite(v);
        r->p[k] = v;
    }
    ok = ok && fgetc(f) == EOF;
    fclose(f);
    if (!ok) printf("Erreur : poids invalides dans %s\n", chemin);
    return ok;
}

int sauver_poids(const Reseau *r, const char *chemin) {
    FILE *f = fopen(chemin, "wb");
    if (!f) {
        printf("Erreur : impossible d'ecrire %s\n", chemin);
        return 0;
    }
    int ok = fwrite(SIGNATURE, 1, 8, f) == 8 && ecrire_u32(f, (uint32_t)r->ne)
          && ecrire_u32(f, (uint32_t)r->nc) && ecrire_u32(f, (uint32_t)r->ns);
    for (int k = 0; ok && k < r->nb; k++) {
        float v = (float)r->p[k];
        uint32_t bits;
        memcpy(&bits, &v, 4);
        ok = ecrire_u32(f, bits);
    }
    if (fclose(f) != 0) ok = 0;
    return ok;
}
