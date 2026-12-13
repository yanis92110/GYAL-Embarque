import csv
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

with open("experiments/quantification.csv") as f:
    lignes = list(csv.DictReader(f))
bits = [32, 8, 4, 2]
fig, axes = plt.subplots(1, 2, figsize=(13, 5), sharey=True)
for ax, colonne, titre in ((axes[0], "acc_clean", "Images propres"),
                           (axes[1], "acc_noisy", "Images bruitées (78 pixels inversés)")):
    for graine, couleur in (("42", "tab:blue"), ("43", "tab:orange"), ("44", "tab:green")):
        for mode, style, nom in (("global", "s--", "globale"), ("layer", "o-", "par couche")):
            taux = [next(float(l[colonne]) for l in lignes if l["seed"] == graine and int(l["bits"]) == b
                         and l["scale_mode"] in (mode, "reference")) for b in bits]
            ax.plot(range(4), taux, style, color=couleur, label=f"graine {graine}, {nom}")
    ax.set_xticks(range(4), [str(b) for b in bits])
    ax.set_title(titre)
    ax.set_xlabel("Bits par poids")
    ax.set_ylabel("Reconnaissance (%)")
    ax.set_ylim(0, 100)
    ax.grid(True, linestyle="--", alpha=0.6)
axes[0].legend(loc="lower left")
plt.tight_layout()
plt.savefig("figures/quantification.png", dpi=150)
