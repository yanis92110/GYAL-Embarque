#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NB_PIXELS 48
#define NB_CLASSES 10
#define GRAINE 42
#define ETA 0.01f
#define MAX_EPOQUES 1000
#define SEUIL_L 1e-4f
#define NB_ESSAIS 50      // variantes bruitées par chiffre
#define BRUIT_PCT 10
#define NB_NIVEAUX 11     // bruit de 0 à 100 % par pas de 10

#define DOSSIER_MOTIFS "student-materials/patterns/"
#define FICHIER_BRUIT "student-materials/noise.csv"

typedef struct {
    int x[NB_PIXELS];
    int classe;
} Motif;

typedef struct {
    float W[NB_CLASSES][NB_PIXELS]; // W[i][j] relie le pixel j à la sortie i
    float b[NB_CLASSES];
} Modele;

// 1. Lecture stricte : 8 lignes de 6 pixels, puis la classe
int lire_motif(const char *chemin, Motif *m) {
    FILE *f = fopen(chemin, "r");
    if (!f) {
        printf("Erreur : impossible d'ouvrir %s\n", chemin);
        return 0;
    }
    char ligne[64];
    int ok = 1;
    for (int l = 0; l < 8 && ok; l++) {
        ok = fgets(ligne, sizeof(ligne), f) != NULL && strcspn(ligne, "\r\n") == 6;
        for (int c = 0; c < 6 && ok; c++) {
            ok = ligne[c] == '*' || ligne[c] == '.';
            m->x[6 * l + c] = (ligne[c] == '*');
        }
    }
    ok = ok && fscanf(f, "%d", &m->classe) == 1 && m->classe >= 0 && m->classe < NB_CLASSES;
    fclose(f);
    if (!ok) printf("Erreur : format invalide dans %s\n", chemin);
    return ok;
}

// 2. Cible d : 1 pour la bonne classe, 0 ailleurs
void cible(int classe, float d[NB_CLASSES]) {
    for (int i = 0; i < NB_CLASSES; i++) d[i] = (i == classe) ? 1.0f : 0.0f;
}

// 3. Initialisation : poids dans [-0,1 ; 0,1], biais à zéro
void initialiser_modele(Modele *m, unsigned int graine) {
    srand(graine);
    for (int i = 0; i < NB_CLASSES; i++) {
        for (int j = 0; j < NB_PIXELS; j++) {
            m->W[i][j] = -0.1f + 0.2f * ((float)rand() / (float)RAND_MAX);
        }
        m->b[i] = 0.0f;
    }
}

// 4. Les dix scores : a_i = somme_j W_ij x_j + b_i
void calculer_scores(const Modele *m, const int x[NB_PIXELS], float a[NB_CLASSES]) {
    for (int i = 0; i < NB_CLASSES; i++) {
        a[i] = m->b[i];
        for (int j = 0; j < NB_PIXELS; j++) a[i] += m->W[i][j] * (float)x[j];
    }
}

// 5. Argmax : le ">" strict garde le plus petit indice en cas d'égalité
int predire(const float a[NB_CLASSES]) {
    int meilleur = 0;
    for (int i = 1; i < NB_CLASSES; i++) {
        if (a[i] > a[meilleur]) meilleur = i;
    }
    return meilleur;
}

// 6. Widrow-Hoff sur chaque sortie ; tous les scores sont calculés avant la mise à jour
void mise_a_jour(Modele *m, const int x[NB_PIXELS], int classe, float eta) {
    float a[NB_CLASSES], d[NB_CLASSES];
    calculer_scores(m, x, a);
    cible(classe, d);
    for (int i = 0; i < NB_CLASSES; i++) {
        float delta = a[i] - d[i];
        for (int j = 0; j < NB_PIXELS; j++) m->W[i][j] -= eta * delta * (float)x[j];
        m->b[i] -= eta * delta;
    }
}

// 7. Évaluation à poids figés : L = (1/2N) somme (d - a)^2 et nombre de bonnes classes
float evaluer(const Modele *m, const Motif *motifs, int n, int *corrects) {
    float somme = 0.0f;
    *corrects = 0;
    for (int k = 0; k < n; k++) {
        float a[NB_CLASSES], d[NB_CLASSES];
        calculer_scores(m, motifs[k].x, a);
        cible(motifs[k].classe, d);
        for (int i = 0; i < NB_CLASSES; i++) somme += (d[i] - a[i]) * (d[i] - a[i]);
        if (predire(a) == motifs[k].classe) (*corrects)++;
    }
    return somme / (2.0f * (float)n);
}

// 8. Ordre de présentation mélangé (Fisher-Yates)
void melanger(int *ordre, int n) {
    for (int k = n - 1; k > 0; k--) {
        int r = rand() % (k + 1);
        int tmp = ordre[k];
        ordre[k] = ordre[r];
        ordre[r] = tmp;
    }
}

// 9. Entraînement ; renvoie 1 si le seuil L <= 1e-4 est atteint, 0 sinon
int entrainer(Modele *m, const Motif motifs[NB_CLASSES], FILE *csv) {
    int ordre[NB_CLASSES], corrects;
    for (int k = 0; k < NB_CLASSES; k++) ordre[k] = k;

    float L = evaluer(m, motifs, NB_CLASSES, &corrects);
    fprintf(csv, "epoque,perte_L,corrects,taux_pct\n");
    fprintf(csv, "0,%e,%d,%.1f\n", L, corrects, 100.0 * corrects / NB_CLASSES);

    int premiere_parfaite = -1;
    for (int epoque = 1; epoque <= MAX_EPOQUES; epoque++) {
        melanger(ordre, NB_CLASSES);
        for (int k = 0; k < NB_CLASSES; k++) {
            mise_a_jour(m, motifs[ordre[k]].x, motifs[ordre[k]].classe, ETA);
        }
        L = evaluer(m, motifs, NB_CLASSES, &corrects);
        fprintf(csv, "%d,%e,%d,%.1f\n", epoque, L, corrects, 100.0 * corrects / NB_CLASSES);

        if (!isfinite(L)) {
            printf("--> Perte non finie a l'epoque %d\n", epoque);
            return 0;
        }
        if (corrects == NB_CLASSES && premiere_parfaite < 0) {
            premiere_parfaite = epoque;
            printf("--> 10/10 pour la premiere fois a l'epoque %d (L = %e)\n", epoque, L);
        }
        if (L <= SEUIL_L) {
            printf("--> Seuil L <= 1e-4 atteint a l'epoque %d (L = %e)\n", epoque, L);
            return 1;
        }
    }
    printf("--> Limite de %d epoques atteinte, seuil NON atteint (L = %e)\n", MAX_EPOQUES, L);
    return 0;
}

// 10. Copies fournies : bonnes réponses par niveau de bruit, et confusion à 10 %
//     (ligne = réel, colonne = prédit)
int evaluer_bruit(const Modele *m, const Motif motifs[NB_CLASSES],
                  int confusion[NB_CLASSES][NB_CLASSES], int bons[NB_NIVEAUX]) {
    FILE *f = fopen(FICHIER_BRUIT, "r");
    if (!f) {
        printf("Erreur : impossible d'ouvrir %s\n", FICHIER_BRUIT);
        return 0;
    }
    memset(confusion, 0, sizeof(int) * NB_CLASSES * NB_CLASSES);
    memset(bons, 0, sizeof(int) * NB_NIVEAUX);

    char ligne[256], pixels[NB_PIXELS + 1];
    int graine, chiffre, p, copie, inverses, lus = 0, ok = 1;
    if (!fgets(ligne, sizeof(ligne), f)) ok = 0; // en-tête
    while (ok && fgets(ligne, sizeof(ligne), f)) {
        if (sscanf(ligne, "%d,%d,%d,%d,%d,%48s", &graine, &chiffre, &p, &copie, &inverses, pixels) != 6
            || strlen(pixels) != NB_PIXELS || chiffre < 0 || chiffre >= NB_CLASSES
            || p < 0 || p > 100 || p % 10 != 0) {
            ok = 0;
            break;
        }

        int x[NB_PIXELS], differents = 0;
        for (int j = 0; j < NB_PIXELS; j++) {
            x[j] = pixels[j] - '0';
            differents += x[j] != motifs[chiffre].x[j];
        }
        if (differents != (NB_PIXELS * p + 50) / 100) ok = 0; // arrondi(48p/100) pixels inversés

        float a[NB_CLASSES];
        calculer_scores(m, x, a);
        int y = predire(a);
        if (y == chiffre) bons[p / 10]++;
        if (p == BRUIT_PCT) confusion[chiffre][y]++;
        lus++;
    }
    fclose(f);
    if (!ok || lus != NB_NIVEAUX * NB_CLASSES * NB_ESSAIS) {
        printf("Erreur : %s invalide (%d copies lues)\n", FICHIER_BRUIT, lus);
        return 0;
    }
    return 1;
}

#ifndef SANS_MAIN
static const char *NOMS[NB_CLASSES] = {
    "zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept", "huit", "neuf"
};

static FILE *creer(const char *chemin) {
    FILE *f = fopen(chemin, "w");
    if (!f) {
        printf("Erreur : impossible d'ecrire %s (lancer depuis la racine du depot)\n", chemin);
        exit(1);
    }
    return f;
}

int main(void) {
    Motif motifs[NB_CLASSES];
    Modele m;
    printf("=== ETAPE 3 : DIX CLASSES ===\n");

    for (int c = 0; c < NB_CLASSES; c++) {
        char chemin[128];
        snprintf(chemin, sizeof(chemin), "%s%s.txt", DOSSIER_MOTIFS, NOMS[c]);
        if (!lire_motif(chemin, &motifs[c])) return 1;
        if (motifs[c].classe != c) {
            printf("Erreur : mauvaise classe dans %s\n", chemin);
            return 1;
        }
    }

    initialiser_modele(&m, GRAINE);
    FILE *f = creer("experiments/apprentissage_etape3.csv");
    entrainer(&m, motifs, f);
    fclose(f);

    printf("\n[Motifs propres]\n");
    f = creer("experiments/predictions_etape3.csv");
    fprintf(f, "reel,predit,score_gagnant,deuxieme_score\n");
    for (int c = 0; c < NB_CLASSES; c++) {
        float a[NB_CLASSES], deuxieme = -INFINITY;
        calculer_scores(&m, motifs[c].x, a);
        int y = predire(a);
        for (int i = 0; i < NB_CLASSES; i++) if (i != y && a[i] > deuxieme) deuxieme = a[i];
        printf("reel %d -> predit %d (score %.4f, deuxieme %.4f)\n", c, y, a[y], deuxieme);
        fprintf(f, "%d,%d,%f,%f\n", c, y, a[y], deuxieme);
    }
    fclose(f);

    int confusion[NB_CLASSES][NB_CLASSES], bons[NB_NIVEAUX];
    if (!evaluer_bruit(&m, motifs, confusion, bons)) return 1;

    printf("\n[Confusion a 10 %% de bruit : ligne = reel, colonne = predit]\n");
    f = creer("experiments/confusion_etape3.csv");
    fprintf(f, "reel");
    for (int i = 0; i < NB_CLASSES; i++) fprintf(f, ",predit_%d", i);
    fprintf(f, "\n");
    for (int c = 0; c < NB_CLASSES; c++) {
        printf("%d |", c);
        fprintf(f, "%d", c);
        for (int i = 0; i < NB_CLASSES; i++) {
            printf(" %3d", confusion[c][i]);
            fprintf(f, ",%d", confusion[c][i]);
        }
        printf("\n");
        fprintf(f, "\n");
    }
    fclose(f);
    printf("Taux global : %d/500 = %.1f %%\n", bons[1], 100.0 * bons[1] / (NB_CLASSES * NB_ESSAIS));

    printf("\n[Reconnaissance selon le bruit]\n");
    f = creer("experiments/bruit_etape3.csv");
    fprintf(f, "p,bons,essais,taux_pct\n");
    for (int n = 0; n < NB_NIVEAUX; n++) {
        double taux = 100.0 * bons[n] / (NB_CLASSES * NB_ESSAIS);
        printf("%3d %% : %5.1f %%\n", 10 * n, taux);
        fprintf(f, "%d,%d,%d,%.1f\n", 10 * n, bons[n], NB_CLASSES * NB_ESSAIS, taux);
    }
    fclose(f);

    f = creer("experiments/poids_etape3.csv");
    fprintf(f, "sortie,pixel,valeur\n");
    for (int i = 0; i < NB_CLASSES; i++) {
        for (int j = 0; j < NB_PIXELS; j++) fprintf(f, "%d,%d,%.9g\n", i, j, m.W[i][j]);
        fprintf(f, "%d,biais,%.9g\n", i, m.b[i]);
    }
    fclose(f);
    return 0;
}
#endif
