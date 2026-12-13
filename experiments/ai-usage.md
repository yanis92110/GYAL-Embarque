# Déclaration d'usage d'IA

Groupe GYAL : Gabriel, Yanis, Ayman, Louaye

Outils : Claude Code (Claude Opus 5.5) et Gemini

## Travail du groupe

- **Tous :** étapes 1 et 2.
- **Ayman :** étape 4, quantification (dont l'hypothèse), débogage, réponses aux fiches.
- **Yanis :** création du dépôt, version C de l'étape 1 avec test au bruit (branche `yanis`), étape 3 avec Louaye (réponses et analyse).
- **Louaye :** étape 3 avec Yanis (réponses et analyse).
- **Gabriel :** calculs sur papier, motifs `zero.txt` et `un.txt`, version C de l'étape 1 (branche `test_Gabriel`).

L'étape 3 a été faite à deux sur le PC d'Ayman : les commits sont donc à son nom.

## Aide de l'IA

La compréhension a été travaillée tout au long du TD, pas à pas : explications, petits exemples, questions auxquelles nous répondions avec nos mots, puis correction de nos réponses avec l'IA. Les points mal compris ont été repris jusqu'à être clairs, par exemple la validation et la rétropropagation.

| Partie | Ce que le groupe a fait | Aide de l'IA | Vérification |
| :--- | :--- | :--- | :--- |
| Étapes 1 et 2 | code de base écrit en commun | amélioration du code | CSV identiques après relance |
| Étape 3 | Yanis et Louaye : réponses aux questions et analyse des résultats (matrice de confusion, image inversée, hasard à 1/10) | code et tests écrits avec l'IA | gradients numériques |
| Étape 4 | sens des corrections dans le petit réseau, rôle de la validation, surapprentissage, choix du pas | code et tests écrits avec l'IA | gradients numériques, `golden.json` |
| Quantification | hypothèse posée avant les mesures (4 bits), comparaison global / par couche, choix final argumenté, répartition Flash / RAM | code et tests écrits avec l'IA | bruit identique à `tools.py` |
| Débogage | paramètres fautifs trouvés par Ayman | test et correction | `gradient_check.py` |
| Fiches, README, CI | calculs sur papier, réponses aux fiches | explications, rédaction et mise en forme | résultats repris des CSV |

## Un exemple réellement corrigé

- **Sortie initiale de l'IA :** « à 2 bits avec l'échelle globale, tous les poids de la première couche sont devenus 0 » pour les trois graines.
- **Pourquoi c'était faux :** le CSV affichait un pourcentage arrondi, « 100,00 % » de zéros. Pour la graine 43, 2 poids sur 78 400 avaient survécu.
- **Comment on l'a vu :** un contrôle séparé, qui vérifiait que chaque poids arrondi valait bien 0, a échoué sur la graine 43.
- **Correction :** `src/quantize.c` écrit maintenant le nombre exact de poids non nuls.
- **Preuve :** entrée `artifacts/poids_g43_eta0.3.bin` en 2 bits global ; attendu 0 poids non nul, obtenu 2 (ligne `43,2,global,W1` de `experiments/quantification_poids.csv`, commit `c8ed06d`). La réponse du réseau reste 5 pour les 10 000 images.

## Compréhension

Voir le bilan individuel : `experiments/bilans/ayman.md`.
