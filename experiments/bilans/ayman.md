# Bilan individuel — Ayman

**Je peux expliquer** la prédiction : on donne une image au réseau, `aller` calcule les dix scores, puis `predire` choisit le chiffre qui a le plus grand. Les poids ne changent pas.

**Je peux aussi expliquer** le choix de 4 bits : parmi les précisions testées (8, 4 et 2 bits), c'est la plus petite qui garde un résultat quasi inchangé par rapport au 32 bits. Avec une échelle par couche, on perd moins de 0,1 point sur les images propres ; à 2 bits, le réseau s'effondre.

**Ce qui a été difficile :** le rôle de la validation, au début. Je l'ai compris maintenant : elle sert à noter le réseau pendant le travail et à choisir les réglages, sans corriger les poids.

**Ce que je ne comprends pas encore :** rien de précis à signaler.
