"""Écrit artifacts/MANIFEST.json : commit, empreintes, configuration, machine. À lancer après benchmark."""
from pathlib import Path
import hashlib, json, os, subprocess, tempfile

os.chdir(Path(__file__).resolve().parents[1])
OPTIONS = ["-O2", "-std=c11", "-Wall", "-Wextra"]
COMMUN = ["src/reseau.c", "src/mnist.c", "src/poids.c"]
PROGRAMMES = {
    "entrainer": ["src/entrainer.c", *COMMUN],
    "tester": ["src/tester.c", *COMMUN],
    "quantize": ["src/quantize.c", "src/quantification.c", *COMMUN],
    "benchmark": ["src/benchmark.c", "src/quantification.c", *COMMUN],
}

def sha(chemin):
    return hashlib.sha256(Path(chemin).read_bytes()).hexdigest()

binaires = {}
with tempfile.TemporaryDirectory() as d:
    for nom, sources in PROGRAMMES.items():
        subprocess.run(["gcc", *OPTIONS, "-o", f"{d}/{nom}", *sources, "-lm"], check=True)
        binaires[nom] = sha(f"{d}/{nom}")

machine = json.loads(Path("experiments/benchmark_machine.json").read_text())
K = int(Path("experiments/benchmark.csv").read_text().splitlines()[1].split(",")[5])
manifeste = {
    "commit_parent": subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True, check=True).stdout.strip(),
    "configuration": {"fichier": "configs/protocol.json", "sha256": sha("configs/protocol.json"),
                      "eta": 0.3, "epoques": 5, "graines": [42, 43, 44]},
    "machine": {c: machine[c] for c in ("cpu", "os", "compilateur", "options")},
    "benchmark": {"K": K, "unite": "ns par lot de K appels ; duree par appel = total_ns / K"},
    "sha256_donnees": {p.name: sha(p) for p in sorted(Path("data/mnist").glob("*-ubyte"))},
    "sha256_poids": {str(p): sha(p) for p in sorted(Path("artifacts").glob("*.bin"))},
    "sha256_binaires": binaires,
    "provenance_poids": "entraines par src/entrainer.c ; les poids de secours ne servent qu'au test golden",
}
Path("artifacts/MANIFEST.json").write_text(json.dumps(manifeste, indent=2, ensure_ascii=False) + "\n")
print("artifacts/MANIFEST.json ecrit")
