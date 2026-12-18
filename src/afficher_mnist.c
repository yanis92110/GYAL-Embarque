// Affiche une image d'apprentissage dans le terminal et l'enregistre en CSV
// gcc -O2 -std=c11 -Wall -Wextra -o afficher_mnist src/afficher_mnist.c src/mnist.c && ./afficher_mnist 0
#include <stdio.h>
#include <stdlib.h>
#include "mnist.h"

int main(int argc, char **argv) {
    Mnist m;
    int r = argc > 1 ? atoi(argv[1]) : 0;
    if (!charger_mnist(&m, "data/mnist/train-images-idx3-ubyte", "data/mnist/train-labels-idx1-ubyte", 60000)) return 1;
    if (r < 0 || r >= m.n) {
        printf("Erreur : indice entre 0 et %d\n", m.n - 1);
        return 1;
    }
    const unsigned char *image = m.pixels + (size_t)r * PIXELS_IMAGE;
    FILE *f = fopen("experiments/image_mnist.csv", "w");
    if (!f) return 1;
    fprintf(f, "indice,label,ligne,colonne,pixel\n");
    int noirs = 0;
    for (int l = 0; l < COTE; l++) {
        for (int c = 0; c < COTE; c++) {
            int p = image[l * COTE + c];
            noirs += p == 0;
            fputs(p == 0 ? " ." : p < 128 ? " +" : " #", stdout);
            fprintf(f, "%d,%d,%d,%d,%d\n", r, m.labels[r], l, c, p);
        }
        putchar('\n');
    }
    fclose(f);
    printf("Image %d, label %d, %d pixels a 0 sur %d\n", r, m.labels[r], noirs, PIXELS_IMAGE);
    liberer_mnist(&m);
    return 0;
}
