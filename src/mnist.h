#ifndef MNIST_H
#define MNIST_H

#define COTE 28
#define PIXELS_IMAGE (COTE * COTE)

typedef struct {
    int n;                 // nombre d'images
    unsigned char *pixels; // n * 784 octets, de 0 (fond) à 255 (trait)
    unsigned char *labels; // n chiffres de 0 à 9
} Mnist;

// Vérifie en-têtes, dimensions, tailles et labels. Renvoie 1 si tout est bon.
int charger_mnist(Mnist *m, const char *images, const char *labels, int n_attendu);
void liberer_mnist(Mnist *m);

#endif
