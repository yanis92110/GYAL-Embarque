# GYAL — du perceptron à MNIST

TD « IA pour les systèmes embarqués » (INEM). Réseaux écrits à la main en C, sans bibliothèque de calcul.

| Partie | État | Résultat |
| :--- | :--- | :--- |
| 1. Un neurone, 0 ou 1 | terminée | 0 erreur sur les motifs propres |
| 2. Widrow–Hoff | terminée | perte sous 10⁻⁴ à l'époque 51 |
| 3. Dix classes | terminée | 10/10 propre, 81 % à 10 % de bruit ; seuil de perte non atteint |
| 4. MNIST 784→100→10 | terminée | 92,64 à 92,73 % sur les 10 000 images de test |
| Mémoire et quantification | terminée | 4 bits par couche : moins de 0,1 point perdu sur images propres |
| Chronométrage | PC seulement | environ 39,5 µs par prédiction |

Poids de secours : utilisés seulement pour vérifier l'inférence (`golden.json`), pas pour nos résultats.

## Relancer

Il faut Python 3 (avec matplotlib pour les figures), GCC et Make.

    make test        # tous les tests, sans MNIST
    make data        # télécharge et vérifie MNIST
    make etape1      # puis etape2, etape3, etape4
    make quantize
    make benchmark
    make manifest

## Où trouver quoi

- Réponses et conclusions : `fiches_reponses.md`
- Hypothèse écrite avant les mesures : `experiments/hypothesis.md`
- CSV bruts : `experiments/` ; figures : `figures/` ; poids et manifeste : `artifacts/`
- Déclaration d'IA : `experiments/ai-usage.md` ; bilans : `experiments/bilans/`
