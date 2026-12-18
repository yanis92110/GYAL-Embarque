#ifndef POIDS_H
#define POIDS_H
#include "reseau.h"

// Format INEMMLP1 : 8 octets de signature, 3 uint32 (784,100,10), 79 510 float32,
// le tout en little-endian. Renvoient 1 si tout est bon, 0 sinon.
int charger_poids(Reseau *r, const char *chemin);
int sauver_poids(const Reseau *r, const char *chemin);

#endif
