import csv
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

def lire(chemin):
    with open(chemin) as f:
        return list(csv.DictReader(f))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5))
for ax, eta, graines in ((ax1, "0.01", (42,)), (ax2, "0.3", (42, 43, 44))):
    for graine, couleur in zip(graines, ("tab:blue", "tab:orange", "tab:green")):
        # L'époque 0 (avant apprentissage) est dans le CSV ; elle écraserait l'échelle
        lignes = [l for l in lire(f"experiments/mnist_g{graine}_eta{eta}.csv") if int(l["epoque"]) > 0]
        epoques = [int(l["epoque"]) for l in lignes]
        ax.plot(epoques, [float(l["perte_train"]) for l in lignes], "o-", color=couleur, label=f"graine {graine}, apprentissage")
        ax.plot(epoques, [float(l["perte_valid"]) for l in lignes], "s--", color=couleur, label=f"graine {graine}, validation")
    ax.set_title(f"Étape 4 : perte avec η = {eta.replace('.', ',')}")
    ax.set_xlabel("Époque")
    ax.set_ylabel("Perte L")
    ax.set_xticks(range(1, 6))
    ax.set_ylim(bottom=0)
    ax.grid(True, linestyle="--", alpha=0.6)
    ax.legend()
plt.tight_layout()
plt.savefig("figures/etape4_pertes.png", dpi=150)
