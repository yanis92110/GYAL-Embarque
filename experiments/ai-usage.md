# Déclaration d'usage d'IA

Membre : Ayman (chaque autre membre complète pour sa partie)
Outils : Claude Code, modèle Claude Opus 5.5 (Anthropic), à partir de l'étape 3 ; Gemini (Google) pour les étapes 1 et 2

| Partie / fichier | Aide demandée | Vérification |
| :--- | :--- | :--- |
| Étapes 1 et 2 : `src/etape1.c`, `src/etape2.c` | base de code écrite par Ayman, puis peaufinée par IA (Gemini, version inconnue) | relance : CSV identiques à ceux du dépôt |
| Étape 3 : `src/etape3.c`, tests, figure | code et tests écrits par l'IA | 490 gradients comparés aux différences finies |
| Étape 4 : `src/reseau.c`, `entrainer.c`, etc. | code et tests écrits par l'IA | valeurs du réseau 2→2→2, gradients, 9 cas de `golden.json` |
| Quantification et chronométrage | code et tests écrits par l'IA ; hypothèse formulée par Ayman | bruit identique à `tools.py`, hypothèse commitée avant |
| `debug_update.py` | test et correction écrits par l'IA ; paramètres fautifs trouvés par Ayman | banc `gradient_check.py` |
| `fiches_reponses.md`, étape 3 et suite | explications et questions posées par l'IA ; réponses d'Ayman corrigées et rédigées par l'IA | résultats repris des CSV |
| CI, manifeste, README, mise en forme du bilan | écrits par l'IA | relance complète sur une copie neuve |

## Un exemple réellement corrigé

- **Sortie initiale de l'IA :** « à 2 bits avec l'échelle globale, tous les poids de la première couche sont devenus 0 » pour les trois graines.
- **Pourquoi c'était faux :** le CSV affichait un pourcentage arrondi, « 100,00 % » de zéros. Pour la graine 43, 2 poids sur 78 400 avaient survécu.
- **Comment on l'a vu :** un contrôle séparé, qui vérifiait que chaque poids arrondi valait bien 0, a échoué sur la graine 43.
- **Correction :** `src/quantize.c` écrit maintenant le nombre exact de poids non nuls.
- **Preuve :** entrée `artifacts/poids_g43_eta0.3.bin` en 2 bits global ; attendu 0 poids non nul, obtenu 2 (ligne `43,2,global,W1` de `experiments/quantification_poids.csv`, commit `c8ed06d`). La réponse du réseau reste 5 pour les 10 000 images.

## Compréhension

Voir le bilan individuel : `experiments/bilans/ayman.md`.
