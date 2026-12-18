# Hypothèse — avant de mesurer

Groupe : GYAL (hypothèse écrite par Ayman)
Date : 2026-12-18
Commit avant résultats : celui qui ajoute ce fichier, juste après 3bd1b0c. Aucun code de quantification n'existe à ce stade.

## Nous pensons que
1. La première dégradation (au moins 1 point perdu) apparaît à **4 bits** ; 8 bits suffit encore.
2. L'échelle **par couche** abîme moins le réseau que l'échelle globale.

## Parce que
1. On passe de 255 niveaux à 15 : on perd énormément de précision, alors que 255 niveaux suffisent vu les valeurs à représenter.
2. Une règle adaptée à chaque couche tombe sur des valeurs plus proches des vrais poids, si les écarts entre les poids des deux couches sont grands.

## L'hypothèse sera contredite si
1. Un modèle perd déjà au moins 1 point à 8 bits, ou si tous perdent moins de 1 point à 4 bits.
2. À nombre de bits égal, l'échelle globale perd moins que l'échelle par couche.

## Protocole commun
Bits 32/8/4/2, graines 42/43/44 (nos propres poids, η = 0,3), échelles globale et par couche, biais inchangés en float32. 10 000 images de test propres et les mêmes avec 78 pixels inversés (graine 2026). Seuil : baisse d'au moins un point face au FP32 de la même graine et de la même condition.

Déjà connu avant cette hypothèse : les taux FP32 sur images propres (92,65 %, 92,73 % et 92,64 %).
