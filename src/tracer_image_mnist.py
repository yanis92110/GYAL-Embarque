import csv
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

with open("experiments/image_mnist.csv") as f:
    lignes = list(csv.DictReader(f))
image = [[0] * 28 for _ in range(28)]
for l in lignes:
    image[int(l["ligne"])][int(l["colonne"])] = int(l["pixel"])

plt.figure(figsize=(4.5, 4))
plt.imshow(image, cmap="gray", vmin=0, vmax=255)
plt.colorbar(label="Valeur du pixel")
plt.title(f"MNIST train n° {lignes[0]['indice']} : label {lignes[0]['label']}")
plt.xlabel("Colonne")
plt.ylabel("Ligne")
plt.tight_layout()
plt.savefig("figures/image_mnist.png", dpi=150)
