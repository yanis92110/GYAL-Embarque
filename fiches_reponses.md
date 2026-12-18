# GYAL — IA pour les systèmes embarqués
## Fiches de travail : Prédis avant de lancer

---

## Étape 1 · Un neurone

### Question 1
**Données :**  
- $x = [1, 0]$  
- $w = [0{,}2 ; -0{,}1]$  
- $b = -0{,}5$  
- Cible attendue : $d = 1$  
- Pas d'apprentissage : $\eta = 0{,}01$

**Calculs et résultats :**
1. **Score $a$ :**  
   $$a = (w_0 \cdot x_0 + w_1 \cdot x_1) + b = (0{,}2 \times 1 + (-0{,}1) \times 0) - 0{,}5 = -0{,}3$$

2. **Décision $\hat{y}$ et erreur $e$ :**  
   Comme $a = -0{,}3 < 0$, la prédiction est $\mathbf{\hat{y} = 0}$.  
   $$e = d - \hat{y} = 1 - 0 = \mathbf{1}$$

3. **Mise à jour des poids et du biais :**  
   - $w_0 \leftarrow w_0 + \eta \cdot e \cdot x_0 = 0{,}2 + (0{,}01 \times 1 \times 1) = \mathbf{0{,}21}$
   - $w_1 \leftarrow w_1 + \eta \cdot e \cdot x_1 = -0{,}1 + (0{,}01 \times 1 \times 0) = \mathbf{-0{,}10}$
   - $b \leftarrow b + \eta \cdot e = -0{,}5 + (0{,}01 \times 1) = \mathbf{-0{,}49}$

---

### Question 2
> *Une erreur nulle sur les deux motifs garantit-elle une erreur nulle à 10 % de bruit ? Pourquoi ?*

**Réponse :**  
**Non, pas forcément.** Avoir une erreur nulle sur les motifs parfaits prouve seulement que le perceptron a mémorisé ces deux exemples précis. Le bruit peut inverser des entrées clés (pixels discriminants) et faire basculer le score du mauvais côté de la frontière de décision, provoquant une erreur de classification.

---

### Question 3
> *À 100 %, combien de pixels changent ? Est-ce encore une petite perturbation ?*

**Réponse :**  
À 100 % de bruit, **les 48 pixels changent** ($n = \text{arrondi}(48 \times 100 / 100) = 48$).  
**Non**, ce n'est plus du tout une petite perturbation : l'image est totalement inversée en son négatif photographique.

---

### Question 4
> *Un classifieur qui répond toujours 0 sur 50 zéros et 50 uns bruités à 50 % reconnaît quelle proportion ?*

**Réponse :**  
Le classifieur reconnaît **50 %** (proportion de **1/2**, soit 50 bonnes réponses sur 100).  
Il a 50/50 sur les zéros et 0/50 sur les uns. C'est la performance du pur hasard sur deux classes équilibrées (classe majoritaire) : un score de 50 % ne signifie donc pas que le modèle a appris.

---

## Étape 2 · Widrow–Hoff

### Question 1
> *Si la classe est correcte mais que le score vaut 0,6 au lieu de 1, la correction s’arrête-t-elle ? Comparer les deux règles.*

**Réponse :**
- **Règle 1 (Perceptron - Étape 1) :**  
  Le score $a = 0{,}6 \ge 0 \implies \hat{y} = 1$.  
  L'erreur vaut $e = d - \hat{y} = 1 - 1 = 0$.  
  → **La correction s'arrête**, le perceptron ne modifie plus ses poids.

- **Règle 2 (Widrow-Hoff - Étape 2) :**  
  La correction est fondée sur la valeur réelle du score :  

  $$\delta = a - d = 0{,}6 - 1{,}0 = -0{,}4 \neq 0$$

  → **La correction continue.** Le neurone continue d'ajuster ses poids pour forcer le score à se rapprocher au plus près de la cible numérique $1{,}0$.
---

### Question 2
> *Que signifie une perte $L$ faible ? Est-ce un pourcentage de bonnes classes ?*

**Réponse :**  
**Non, ce n'est pas un pourcentage de bonnes classes** (ce n'est pas une mesure d'*accuracy*).  
Une perte $L$ faible signifie que l'erreur quadratique moyenne $\frac{1}{2N}\sum (d_k - a_k)^2$ est proche de 0. Cela indique que les scores continus prédits sont numériquement très proches des cibles 0 et 1, ce qui constitue une mesure de précision continue et non une simple classification binaire.

---

### Question 3
> *Combien vaut $\eta \|[x, 1]\|^2$ pour un motif choisi ? Pourquoi compter aussi le biais ?*

**Réponse :**  
La norme au carré du vecteur étendu $\|[x, 1]\|^2$ correspond au nombre de pixels allumés ($=1$) plus $1^2$ pour le terme de biais :
- **Pour le chiffre 0 (`zero.txt`, 16 pixels allumés) :**  
  $$\|[x, 1]\|^2 = 16 + 1 = 17 \implies \eta \|[x, 1]\|^2 = 0{,}01 \times 17 = \mathbf{0{,}17}$$
- **Pour le chiffre 1 (`un.txt`, 8 pixels allumés) :**  
  $$\|[x, 1]\|^2 = 8 + 1 = 9 \implies \eta \|[x, 1]\|^2 = 0{,}01 \times 9 = \mathbf{0{,}09}$$

**Pourquoi compter le biais ?**  
Le biais $b$ se met à jour exactement comme un poids connecté à une entrée constante égale à $1$. Il intervient donc dans le pas effectif de la descente de gradient. La condition de stabilité locale $\eta \|[x, 1]\|^2 < 2$ est largement respectée ($0{,}17 \ll 2$), garantissant la convergence sans divergence numérique.

---

### Question 4
> *Pourquoi garder les mêmes poids initiaux, copies bruitées et ordre des exemples pour comparer deux règles ?*

**Réponse :**  
Pour assurer la **reproductibilité scientifique** (*ceteris paribus* : toutes choses étant égales par ailleurs). En figeant la graine d'initialisation, le jeu de test bruité et l'ordre des présentations, on s'assure que tout écart de performance provient **uniquement du changement de règle d'apprentissage** (Perceptron vs Widrow-Hoff) et non d'un tirage aléatoire favorable.

---

### Résultats observés et comparaison expérimentale

#### Tableau récapitulatif :
| Méthode | Chiffre 0 propre (score, préd.) | Chiffre 1 propre (score, préd.) | Erreur 10 % (0 / 1) | Erreur 30 % (0 / 1) | Erreur 50 % (0 / 1) |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Perceptron (Étape 1)** | -0,1587 (0) | +0,0240 (1) | 8,0 % / 54,0 % | 10,0 % / 68,0 % | 14,0 % / 86,0 % |
| **Widrow–Hoff (Étape 2)** | +0,0086 (0) | +0,9826 (1) | 4,0 % / 2,0 % | 4,0 % / 44,0 % | 12,0 % / 84,0 % |

#### Les quatre phrases de conclusion :
1. **Règle la plus performante :**  
   *« La règle de Widrow-Hoff est nettement plus robuste que celle du perceptron, particulièrement pour les faibles et moyens niveaux de bruit (10 % à 30 %). »*
2. **Gain par chiffre :**  
   *« Le chiffre 1 bénéficie d'un gain spectaculaire de robustesse à 10 % de bruit (l'erreur chute de 54 % à 2 %) car son score appris (0,9826) se situe désormais très loin du seuil de décision (0,5). »*
3. **Comportement du chiffre 0 :**  
   *« Le chiffre 0 conserve une excellente résistance au bruit sur les deux méthodes (erreur inférieure à 12 % jusqu'à 30 % de bruit), mais ses scores sont plus équilibrés avec Widrow-Hoff. »*
4. **Limites observées :**  
   *« Au-delà de 60 % de bruit, les deux règles s'effondrent de manière similaire, Widrow-Hoff réduisant une erreur quadratique sans pour autant garantir une symétrie parfaite ni une immunité totale aux très fortes corruptions. »*

---

## Étape 3 · Dix classes

### Question 1
> *Combien faut-il de poids et de biais ? Que fait argmax si deux scores sont égaux ?*

**Réponse :**  
Il y a 10 neurones reliés chacun aux 48 pixels, donc $10 \times 48 = \mathbf{480}$ **poids**, plus un biais par neurone, donc **10 biais** (490 paramètres).  
En cas d'égalité, argmax garde **le plus petit indice** : la comparaison `>` est stricte, donc un score égal ne remplace pas le premier trouvé. Avec `>=`, ce serait le dernier.

---

### Question 2
> *Que représentent une ligne et une colonne de la matrice de confusion ? Combien d'essais dans chaque ligne ?*

**Réponse :**  
Une **ligne** est le chiffre réel (celui qu'on montre), une **colonne** est le chiffre prédit. Chaque ligne contient **50 essais**.  
Exemple : le 6 sur la ligne du 5, colonne 8, signifie que 6 copies du chiffre 5 ont été prises pour un 8. Les bonnes réponses sont sur la diagonale.

---

### Question 3
> *Le modèle connaît les dix motifs : doit-il reconnaître leurs variantes à 10 % ? Et à 100 % ?*

**Réponse :**  
**À 10 %, ce n'est pas garanti.** Les pixels inversés modifient les scores : un autre neurone, sensible à ces pixels, peut passer devant le bon. Résultat observé : 81 % (405/500).  
**À 100 %, non.** L'image est le négatif du chiffre : la forme reste reconnaissable à l'œil, mais le modèle additionne les poids des pixels allumés, qui sont alors exactement ceux qui étaient éteints. Résultat observé : 0 %.

---

### Question 4
> *Un classifieur constant sur dix classes équilibrées reconnaît quelle proportion sans apprentissage ?*

**Réponse :**  
**1/10, soit 10 %** : il a toujours bon sur une classe et toujours faux sur les neuf autres.

---

### Résultats observés

| Bruit | 0 % | 10 % | 20 % | 30 % | 50 % | 100 % |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **Reconnaissance** | 100 % | 81,0 % | 48,6 % | 29,6 % | 10,0 % | 0 % |

#### Les quatre phrases de conclusion :
1. **Confusions :** la plus fréquente est le 5 pris pour un 6 (7 fois sur 50), et le 8 attire le plus d'erreurs (32 sur 95).
2. **Limite :** le 10/10 sur les motifs propres ne prouve pas que le réseau reconnaît toutes les écritures, car il n'a appris qu'un seul dessin par chiffre.
3. **Apprentissage :** le réseau atteint 10/10 dès l'époque 13, mais la perte continue de baisser car les scores se rapprochent de leurs cibles ; après 1 000 époques elle vaut 1,22×10⁻⁴, donc le seuil de 10⁻⁴ n'est pas atteint.
4. **Bruit :** la reconnaissance passe de 81 % à 10 % de bruit à 10 % à 50 % de bruit, soit le niveau du hasard sur dix classes.

---

## Étape 4 · MNIST

### Question 1
> *Après le premier poids corrigé, peut-on utiliser ce poids nouveau pour calculer les autres gradients ? Pourquoi ?*

**Réponse :**  
**Non.** L'erreur qu'on fait remonter a été mesurée avec les anciens poids. Utiliser un poids déjà corrigé mélangerait deux réseaux différents et donnerait un gradient légèrement faux. On calcule donc toutes les corrections avec les anciens poids, puis on les applique toutes.

---

### Question 2
> *Pourquoi apprendre sur 0–4 999, choisir sur 5 000–5 999 et réserver t10k ?*

**Réponse :**  
- **Apprentissage (0–4 999) :** sert à corriger les poids. La note y est biaisée, car le modèle s'est ajusté sur ces images.
- **Validation (5 000–5 999) :** sert à choisir les réglages, sans corriger les poids. La meilleure note parmi plusieurs essais est un peu optimiste, car on garde aussi la part de chance.
- **Test (t10k) :** utilisé une seule fois, quand tout est décidé, pour avoir une note honnête sur des images jamais vues.

---

### Question 3
> *La somme des dix sorties sigmoïdes doit-elle être égale à 1 ? Comment choisir la classe ?*

**Réponse :**  
**Non.** Chaque sigmoïde est calculée indépendamment des autres, donc rien n'impose leur somme : ce sont des scores, pas des probabilités. On choisit la classe qui a **la plus grande sortie** (argmax).

---

### Question 4
> *Si des poids de secours fonctionnent, qu'est-ce que cela prouve — et ne prouve pas — de votre propre programme ?*

**Réponse :**  
**Cela prouve** que la lecture des images et des poids et le calcul des sorties (propagation avant) fonctionnent.  
**Cela ne prouve pas** que l'apprentissage est correct : l'erreur, la rétropropagation et la mise à jour des poids n'ont pas été utilisées.

---

### Résultats observés

Réseau 784→100→10, images 0–4 999 pour l'apprentissage, 5 000–5 999 pour la validation, 5 époques. Poids gardés : ceux de plus faible perte de validation (époque 5 à chaque fois). Nos propres poids, pas ceux de secours.

| η | Graine | Apprentissage | Validation | Test (10 000 images) |
| :---: | :---: | :---: | :---: | :---: |
| 0,01 | 42 | 79,06 % | 79,60 % | non évalué (premier essai) |
| 0,3 | 42 | 96,86 % | 93,60 % | **92,65 %** |
| 0,3 | 43 | 97,04 % | 93,70 % | **92,73 %** |
| 0,3 | 44 | 96,58 % | 93,60 % | **92,64 %** |

Dix premières images de test (graine 42) :

| Réel | 7 | 2 | 1 | 0 | 4 | 1 | 4 | 9 | 5 | 9 |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **Prédit** | 7 | 2 | 1 | 0 | 4 | 1 | 4 | 9 | **6** | 9 |

#### Comment l'erreur de sortie corrige-t-elle aussi la couche cachée ?
On n'a pas de cible pour les neurones cachés, mais on peut savoir dans quelle direction ils auraient dû aller. Chaque sortie envoie une demande (monter ou descendre) à travers le poids qui la relie au neurone caché, et on additionne ces demandes : c'est $\sum_i W^{(2)}_{ih}\,\delta_i$. On corrige ensuite, en fonction de cette direction, les poids situés **avant** le neurone caché.

#### Observations :
- Avec η = 0,01, le réseau apprend mais trop lentement pour 5 époques.
- Avec η = 0,3, la perte de validation baisse jusqu'à l'époque 5 : pas de signe net de surapprentissage.
- L'apprentissage est environ 3 points au-dessus de la validation, car le réseau s'est ajusté sur ces images.
- Fichiers : `experiments/mnist_*.csv`, `experiments/test_mnist.csv`, `figures/etape4_pertes.png`, trace 2→2→2 dans `experiments/trace_mini_reseau.txt`.

---

## Bloc final · Mémoire et quantification

### Budget mémoire (tout est **calculé**, rien n'est mesuré sur carte)

| Élément | Calcul | Taille |
| :--- | :--- | ---: |
| Matrices en float32 | 79 400 × 4 | 317 600 octets |
| Biais en float32 | 110 × 4 | 440 octets |
| **Modèle complet en float32** | 79 510 × 4 | **318 040 octets (310,6 Kio)** |
| Modèle complet si tout était en int8 | 79 510 × 1 | 79 510 octets (77,6 Kio) |
| Matrices en 8 / 4 / 2 bits | 79 400 × bits / 8 | 79 400 / 39 700 / 19 850 octets |
| Échelles en float32 | globale : 1 ; par couche : 2 | 4 ou 8 octets |
| Tampons d'une inférence | (784 + 100 + 10) × 4 | 3 576 octets (3,5 Kio) |

Raspberry Pi Pico (documentation) : 264 Kio de SRAM, 2 Mio de Flash. En float32, le modèle tient dans la Flash mais pas en RAM. Il n'est pas impossible pour autant : les poids ne changent pas pendant l'inférence et peuvent être lus depuis la Flash ; seuls les tampons doivent être en RAM. Le code, la pile et le runtime s'ajoutent et ne sont pas comptés.

### Résultats de la quantification
Hypothèse commitée avant les mesures : `0ab77fb`. Données : `experiments/quantification.csv`, figure : `figures/quantification.png`.

Écart en points par rapport au FP32 de la même graine et de la même condition (graines 42 / 43 / 44, **gras** = au moins 1 point perdu) :

| Bits | Échelle | Images propres | Images bruitées |
| :---: | :--- | :---: | :---: |
| 8 | globale | +0,01 / −0,04 / −0,04 | 0,00 / +0,01 / +0,02 |
| 8 | par couche | 0,00 / −0,03 / +0,01 | −0,02 / +0,03 / +0,03 |
| 4 | globale | −0,58 / −0,60 / **−1,20** | +1,94 / +0,41 / +2,30 |
| 4 | par couche | −0,01 / −0,07 / +0,22 | +0,27 / +0,91 / +1,28 |
| 2 | globale | **−83,73 / −83,81 / −83,72** | **−74,36 / −77,13 / −76,21** |
| 2 | par couche | **−75,69 / −83,81 / −73,96** | **−69,94 / −77,13 / −69,05** |

#### Conclusion :
1. **Premier niveau dégradé :** nous avions prévu 4 bits. Ce n'est vrai que dans un cas (graine 44, échelle globale, images propres). Dans tous les autres cas, le seuil est franchi à 2 bits.
2. **Échelle :** par couche abîme moins à 4 bits sur images propres, pour les trois graines. Sur images bruitées à 4 bits, l'échelle globale fait mieux pour les graines 42 et 44 : notre hypothèse n'est donc pas vérifiée partout.
3. **Cas non monotone :** à 4 bits, la reconnaissance des images bruitées augmente. Nous n'avons pas vérifié pourquoi.
4. **Échec à 2 bits :** avec l'échelle globale, la première couche est effacée (0, 2 et 0 poids non nuls sur 78 400). Le réseau ne voit plus l'image et répond toujours 5 : 892 images sur 10 000, soit 8,92 %.
5. **Choix pour une Pico :** 4 bits par couche. La reconnaissance est quasi identique au FP32 et la place gagnée permettrait un modèle plus grand. Le léger mieux observé est trop petit pour être retenu.
6. **Limites :** un seul type de réseau, MNIST, un seul type de bruit, et un calcul qui reste flottant (les poids sont reconstruits avant l'inférence). Prochain test indépendant : vérifier l'effet du 4 bits sur le bruit avec de nouvelles graines et une autre graine de bruit.

---

### Chronométrage (**mesuré** sur PC, pas sur carte)

Intel Core i5-1335U, Linux, GCC 15.2.0, `-O2`. Une prédiction = aller + argmax, entrées déjà préparées. 3 campagnes de 10 paires, ordre inversé à chaque paire, K = 4 096 appels par lot, graine 42, échelle par couche. Données : `experiments/benchmark.csv` et `experiments/benchmark_machine.json`. Relancer : `python3 src/benchmark.py`.

| Variante | FP32 : médiane (min–max) | Variante : médiane (min–max) | Rapport médian des paires |
| :---: | :---: | :---: | :---: |
| 8 bits | 39,53 µs (39,45–42,94) | 39,59 µs (39,50–43,75) | 1,0009 |
| 4 bits | 39,51 µs (39,39–39,98) | 39,51 µs (39,42–40,08) | 0,9999 |
| 2 bits | 39,51 µs (39,43–39,66) | 39,51 µs (39,46–39,69) | 1,0000 |

**Prévision :** la version 4 bits serait plus rapide, car il n'y a rien à déballer.  
**Observation :** aucune différence de temps visible. Les poids arrondis sont toujours stockés en float32 : il y a autant de données à lire et autant de multiplications. Cette simulation montre l'effet de la quantification sur la reconnaissance, pas un gain de vitesse ou de mémoire réel.  
**Non mesuré :** Raspberry Pi, microcontrôleur, énergie, fréquence du processeur pendant l'essai.

---

## Déboguer · Le défaut volontaire de `debug_update.py`

- **Paramètres concernés :** positions 10 et 11 sur 12, c'est-à-dire les deux **biais des sorties** (b2).
- **Cause :** la boucle s'arrête à `len(theta)-2`. Les deux dernières valeurs ont été prises pour des métadonnées, alors que ce sont des paramètres à apprendre.
- **Test qui échoue avant correction :** le banc du prof compare l'effet de la mise à jour à la dérivée numérique. Pour les positions 10 et 11, la mise à jour applique 0 au lieu de −0,117727 et +0,114989.
- **Correction :** parcourir tous les paramètres (`src/update_corrige.py`).
- **Test qui passe après correction :** les 12 positions sont conformes (`tests/test_debug_update.py`).
