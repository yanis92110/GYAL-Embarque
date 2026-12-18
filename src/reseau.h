#ifndef RESEAU_H
#define RESEAU_H

// float par défaut ; les tests de gradient compilent avec -DREEL=double
#ifndef REEL
#define REEL float
#endif

// Réseau entrées -> cachés -> sorties, sigmoïde partout.
// Les paramètres sont dans un seul bloc, dans l'ordre du sujet : W1, b1, W2, b2.
typedef struct {
    int ne, nc, ns;          // nombre d'entrées, de cachés, de sorties
    int nb;                  // nombre total de paramètres
    REEL *p;                 // le bloc complet
    REEL *W1, *b1, *W2, *b2; // raccourcis vers l'intérieur du bloc
    REEL *z, *s;             // valeurs des cachés et des sorties
    REEL *dc, *ds;           // signaux d'erreur (delta) des cachés et des sorties
} Reseau;

int creer_reseau(Reseau *r, int ne, int nc, int ns);
void liberer_reseau(Reseau *r);
REEL sigmoide(REEL u);
void aller(Reseau *r, const REEL *x);
REEL perte(const Reseau *r, const REEL *d);
void retour(Reseau *r, const REEL *d);
void corriger(Reseau *r, const REEL *x, REEL eta);
int predire(const Reseau *r);

#endif
