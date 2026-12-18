// gcc -O2 -std=c11 -Wall -Wextra -o /tmp/test_etape3 tests/test_etape3.c -lm && /tmp/test_etape3
#define SANS_MAIN
#include "../src/etape3.c"

static int echecs = 0;
static void verifier(int condition, const char *nom) {
    printf("%s : %s\n", condition ? "ok   " : "ECHEC", nom);
    if (!condition) echecs++;
}

int main(void) {
    Modele m;
    verifier(sizeof(m.W) / sizeof(float) == 480 && sizeof(m.b) / sizeof(float) == 10,
             "480 poids et 10 biais");

    initialiser_modele(&m, GRAINE);
    int bornes = 1;
    for (int i = 0; i < NB_CLASSES; i++) {
        if (m.b[i] != 0.0f) bornes = 0;
        for (int j = 0; j < NB_PIXELS; j++) if (fabsf(m.W[i][j]) > 0.1001f) bornes = 0;
    }
    verifier(bornes, "poids initiaux dans [-0,1 ; 0,1], biais nuls");

    float egalite[NB_CLASSES] = {0, 3, 1, 3, 0, 0, 0, 0, 0, 3};
    verifier(predire(egalite) == 1, "argmax : plus petit indice en cas d'egalite");
    float negatifs[NB_CLASSES] = {-5, -4, -3, -2, -1, -2, -3, -4, -5, -6};
    verifier(predire(negatifs) == 4, "argmax avec des scores tous negatifs");

    // Cas fait main : W=0, b=0, 2 pixels actifs, classe 2, eta=0,01
    // scores = 0, donc delta_2 = -1 et les autres 0 : W[2][actif] = b[2] = 0,01
    Motif k = {.classe = 2};
    k.x[0] = k.x[7] = 1;
    memset(&m, 0, sizeof(m));
    mise_a_jour(&m, k.x, k.classe, 0.01f);
    verifier(fabsf(m.W[2][0] - 0.01f) < 1e-7f && fabsf(m.W[2][7] - 0.01f) < 1e-7f
             && fabsf(m.b[2] - 0.01f) < 1e-7f, "mise a jour calculee a la main");
    verifier(m.W[2][1] == 0.0f && m.W[3][0] == 0.0f && m.b[3] == 0.0f,
             "pixel eteint et sortie deja juste : inchanges");

    // Gradient : (avant - apres)/eta doit valoir la derivee numerique de L (N=1)
    Modele avant, apres, t;
    initialiser_modele(&avant, 7);
    apres = avant;
    mise_a_jour(&apres, k.x, k.classe, 0.01f);
    int c, gradient_ok = 1;
    const float h = 1e-2f;
    for (int i = 0; i < NB_CLASSES; i++) {
        for (int j = 0; j <= NB_PIXELS; j++) { // j == 48 : le biais
            float *p = (j < NB_PIXELS) ? &t.W[i][j] : &t.b[i];
            t = avant; *p += h; float plus = evaluer(&t, &k, 1, &c);
            t = avant; *p -= h; float moins = evaluer(&t, &k, 1, &c);
            float numerique = (plus - moins) / (2 * h);
            float analytique = (j < NB_PIXELS) ? (avant.W[i][j] - apres.W[i][j]) / 0.01f
                                               : (avant.b[i] - apres.b[i]) / 0.01f;
            if (fabsf(numerique - analytique) > 1e-3f) gradient_ok = 0;
        }
    }
    verifier(gradient_ok, "490 gradients conformes aux differences finies");

    Motif cinq;
    verifier(lire_motif("student-materials/patterns/cinq.txt", &cinq) && cinq.classe == 5
             && cinq.x[7] == 1 && cinq.x[0] == 0, "lecture de cinq.txt (fins de ligne CRLF)");
    verifier(!lire_motif("student-materials/README.md", &cinq), "fichier mal forme refuse");

    printf("%s\n", echecs ? "DES TESTS ECHOUENT" : "Tous les tests passent");
    return echecs != 0;
}
