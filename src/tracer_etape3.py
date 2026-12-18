import csv
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

with open("experiments/apprentissage_etape3.csv") as f:
    lignes = list(csv.DictReader(f))
epoques = [int(l["epoque"]) for l in lignes]
taux = [float(l["taux_pct"]) for l in lignes]

with open("experiments/confusion_etape3.csv") as f:
    confusion = [[int(v) for v in ligne[1:]] for ligne in list(csv.reader(f))[1:]]
bons = sum(confusion[c][c] for c in range(10))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5.5))

# Échelle symlog : tout se joue dans les premières époques, et l'époque 0 reste visible
ax1.plot(epoques, taux, color="purple", linewidth=2)
ax1.set_xscale("symlog", linthresh=1)
ax1.set_xlim(left=0)
ax1.set_ylim(-5, 105)
ax1.set_title("Étape 3 : reconnaissance des dix motifs propres")
ax1.set_xlabel("Époque (échelle log, 0 = avant apprentissage)")
ax1.set_ylabel("Taux de reconnaissance (%)")
ax1.grid(True, linestyle="--", alpha=0.6)

image = ax2.imshow(confusion, cmap="Blues", vmin=0, vmax=50)
for reel in range(10):
    for predit in range(10):
        n = confusion[reel][predit]
        if n:
            ax2.text(predit, reel, n, ha="center", va="center",
                     color="white" if n > 25 else "black")
ax2.set_xticks(range(10))
ax2.set_yticks(range(10))
ax2.set_title(f"Confusion à 10 % de bruit ({bons}/500 = {bons / 5:.1f} %)")
ax2.set_xlabel("Chiffre prédit")
ax2.set_ylabel("Chiffre réel")
fig.colorbar(image, ax=ax2, label="Nombre d'essais (50 par ligne)")

plt.tight_layout()
plt.savefig("figures/etape3_resultats.png", dpi=150)
print("Figure sauvegardée dans figures/etape3_resultats.png")
