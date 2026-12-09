#include <stdio.h>
#include <stdlib.h>
#include "mnist.h"

// Entier de 32 bits big-endian : l'octet de poids fort vient en premier
static unsigned int lire_u32(const unsigned char *o) {
    return (unsigned int)o[0] << 24 | (unsigned int)o[1] << 16 | (unsigned int)o[2] << 8 | o[3];
}

// Lit un fichier IDX et renvoie ses données sans l'en-tête, ou NULL si le format est inattendu
static unsigned char *lire_idx(const char *chemin, const unsigned int *entete, int nb_entete, size_t taille) {
    FILE *f = fopen(chemin, "rb");
    if (!f) {
        printf("Erreur : impossible d'ouvrir %s\n", chemin);
        return NULL;
    }
    int ok = 1;
    for (int k = 0; k < nb_entete && ok; k++) {
        unsigned char o[4];
        ok = fread(o, 1, 4, f) == 4 && lire_u32(o) == entete[k];
    }
    unsigned char *donnees = ok ? malloc(taille) : NULL;
    // La taille doit être exacte : toutes les données, puis la fin du fichier
    ok = donnees && fread(donnees, 1, taille, f) == taille && fgetc(f) == EOF;
    fclose(f);
    if (!ok) {
        printf("Erreur : format IDX inattendu dans %s\n", chemin);
        free(donnees);
        return NULL;
    }
    return donnees;
}

int charger_mnist(Mnist *m, const char *images, const char *labels, int n) {
    const unsigned int entete_images[4] = {2051, (unsigned int)n, COTE, COTE};
    const unsigned int entete_labels[2] = {2049, (unsigned int)n};
    m->n = n;
    m->pixels = lire_idx(images, entete_images, 4, (size_t)n * PIXELS_IMAGE);
    m->labels = lire_idx(labels, entete_labels, 2, (size_t)n);
    int ok = m->pixels && m->labels;
    for (int k = 0; ok && k < n; k++) {
        if (m->labels[k] > 9) {
            printf("Erreur : label hors de 0..9\n");
            ok = 0;
        }
    }
    if (!ok) liberer_mnist(m);
    return ok;
}

void liberer_mnist(Mnist *m) {
    free(m->pixels);
    free(m->labels);
    m->pixels = m->labels = NULL;
}
