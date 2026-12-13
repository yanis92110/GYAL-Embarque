# Inférence C

L'inférence seule est `src/inference.c` (avec `src/reseau.c` et `src/poids.c`) :

    gcc -O2 -std=c11 -Wall -Wextra -o inference src/inference.c src/reseau.c src/poids.c -lm

Testée sur PC uniquement. Aucune mesure sur Raspberry Pi ni microcontrôleur.
