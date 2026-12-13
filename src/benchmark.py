"""Compile et lance le chronométrage, note la machine, puis résume : python3 src/benchmark.py"""
from pathlib import Path
from statistics import median
import csv, json, os, platform, subprocess, tempfile

os.chdir(Path(__file__).resolve().parents[1])
OPTIONS = ["-O2", "-std=c11", "-Wall", "-Wextra"]
SOURCES = ["src/benchmark.c", "src/quantification.c", "src/reseau.c", "src/mnist.c", "src/poids.c"]

def lire(chemin):
    try:
        return Path(chemin).read_text().strip()
    except OSError:
        return "non accessible"

def temperatures():
    return {f"{z.name} ({lire(z / 'type')})": lire(z / "temp") for z in sorted(Path("/sys/class/thermal").glob("thermal_zone*"))}

cpu = next((l.split(":", 1)[1].strip() for l in lire("/proc/cpuinfo").splitlines() if l.startswith("model name")), "inconnu")
machine = {
    "cpu": cpu,
    "os": platform.platform(),
    "compilateur": subprocess.run(["gcc", "--version"], capture_output=True, text=True).stdout.splitlines()[0],
    "options": " ".join(OPTIONS),
    "gouverneur": lire("/sys/devices/system/cpu/cpu0/cpufreq/scaling_governor"),
    "perimetre": "aller + argmax + checksum ; entrees deja preparees ; poids reconstruits en float32",
    "charge_avant": os.getloadavg(), "temperatures_avant_milli_C": temperatures(),
}
with tempfile.TemporaryDirectory() as d:
    subprocess.run(["gcc", *OPTIONS, "-o", f"{d}/b", *SOURCES, "-lm"], check=True)
    subprocess.run([f"{d}/b"], check=True)
machine["charge_apres"] = os.getloadavg()
machine["temperatures_apres_milli_C"] = temperatures()
Path("experiments/benchmark_machine.json").write_text(json.dumps(machine, indent=2, ensure_ascii=False) + "\n")

with open("experiments/benchmark.csv") as f:
    lignes = list(csv.DictReader(f))
print(f"{cpu} | K = {lignes[0]['K']} | charge {machine['charge_avant'][0]:.2f} -> {machine['charge_apres'][0]:.2f}")
for v in ("8", "4", "2"):
    paires = {}
    for l in lignes:
        if l["variant_bits"] == v:
            paires.setdefault((l["campaign"], l["pair"]), {})[l["measured_bits"]] = int(l["total_ns"]) / int(l["K"]) / 1000
    for nom, t in (("FP32", [p["32"] for p in paires.values()]), (f"{v} bits", [p[v] for p in paires.values()])):
        print(f"  {nom:7s} mediane {median(t):.2f} us  min {min(t):.2f}  max {max(t):.2f}")
    rapports = [p[v] / p["32"] for p in paires.values()]
    print(f"  rapport {v} bits / FP32 : mediane {median(rapports):.4f}  min {min(rapports):.4f}  max {max(rapports):.4f}")
