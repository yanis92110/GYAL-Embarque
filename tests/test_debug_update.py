"""Le défaut volontaire de debug_update.py, prouvé sur le cas 2->2->2 de toy_case.json."""
from pathlib import Path
import json, math, sys, unittest

RACINE = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(RACINE / "student-materials"), str(RACINE / "src")]
from gradient_check import check_gradient, gradients_from_step
import debug_update, update_corrige

CAS = json.loads((RACINE / "student-materials/toy_case.json").read_text())
X, D, THETA = CAS["inputs"], CAS["target"], CAS["parameters"]

def sigmoide(u):
    return 1 / (1 + math.exp(-u))

def aller(t):
    """Ordre des 12 paramètres : W1 (0-3), b1 (4-5), W2 (6-9), b2 (10-11)."""
    z = [sigmoide(t[2*h] * X[0] + t[2*h + 1] * X[1] + t[4 + h]) for h in range(2)]
    s = [sigmoide(t[6 + 2*i] * z[0] + t[7 + 2*i] * z[1] + t[10 + i]) for i in range(2)]
    return z, s

def perte(t):
    _, s = aller(t)
    return sum((d - v) ** 2 for d, v in zip(D, s)) / 2

def gradient(t):
    z, s = aller(t)
    ds = [(s[i] - D[i]) * s[i] * (1 - s[i]) for i in range(2)]
    dc = [z[h] * (1 - z[h]) * sum(t[6 + 2*i + h] * ds[i] for i in range(2)) for h in range(2)]
    return [dc[h] * X[j] for h in range(2) for j in range(2)] + dc \
         + [ds[i] * z[h] for i in range(2) for h in range(2)] + ds

def positions_fausses(update):
    """Compare l'effet réel de la mise à jour à la dérivée numérique de la perte."""
    pas = lambda t, eta: update(t, gradient(t), eta)
    lignes = check_gradient(THETA, perte, lambda t: gradients_from_step(t, pas))
    return [l["index"] for l in lignes if not l["passed"]]

class TestsDebugUpdate(unittest.TestCase):
    def test_notre_gradient_est_juste(self):
        self.assertTrue(all(l["passed"] for l in check_gradient(THETA, perte, gradient)))

    def test_le_banc_detecte_le_defaut(self):
        self.assertEqual(positions_fausses(debug_update.update), [10, 11])

    def test_version_corrigee(self):
        self.assertEqual(positions_fausses(update_corrige.update), [])

if __name__ == "__main__":
    unittest.main()
