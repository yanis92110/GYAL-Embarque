#ifndef QUANTIFICATION_H
#define QUANTIFICATION_H
#include <stdint.h>
#include "reseau.h"

typedef enum { ECHELLE_GLOBALE, ECHELLE_PAR_COUCHE } ModeEchelle;

// Arrondit W1 et W2 sur `bits` bits puis les reconstruit en flottant. Les biais ne changent pas.
void quantifier(Reseau *r, int bits, ModeEchelle mode);

// Bruit commun du sujet : inverse 78 pixels distincts par image (p <- 255 - p).
// Même générateur que mnist_noisy_pixels dans student-materials/tools.py.
void bruiter_mnist(unsigned char *pixels, int n, uint32_t graine);

#endif
