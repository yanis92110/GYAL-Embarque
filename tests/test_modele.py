"""Compile le code C et le teste. Lancer : python3 -m unittest discover -s tests -v"""
from pathlib import Path
import json, subprocess, tempfile, unittest

RACINE = Path(__file__).resolve().parents[1]
PROF = RACINE / "student-materials"

def compiler(sortie, sources, *options):
    subprocess.run(["gcc", "-O2", "-std=c11", "-Wall", "-Wextra", "-Werror", *options, "-Isrc",
                    "-o", str(sortie), *sources, "-lm"], cwd=RACINE, check=True)

class TestsModele(unittest.TestCase):
    def setUp(self):
        dossier = tempfile.TemporaryDirectory()
        self.addCleanup(dossier.cleanup)
        self.tmp = Path(dossier.name)

    def lancer_tests_c(self, sources, *options):
        compiler(self.tmp / "t", sources, *options)
        res = subprocess.run([self.tmp / "t"], cwd=RACINE, capture_output=True, text=True)
        self.assertEqual(res.returncode, 0, res.stdout)

    def test_etape3(self):
        self.lancer_tests_c(["tests/test_etape3.c"])

    def test_reseau_et_gradients(self):
        self.lancer_tests_c(["tests/test_reseau.c", "src/reseau.c"], "-DREEL=double")

    def test_golden_et_rechargement(self):
        """Sorties conformes à celles du prof, et poids identiques après sauvegarde."""
        compiler(self.tmp / "inf", ["src/inference.c", "src/reseau.c", "src/poids.c"])
        cas = json.loads((PROF / "golden.json").read_text())
        self.assertEqual(len(cas), 9)
        for c in cas:
            with self.subTest(graine=c["seed"], image=c["index"]):
                poids = PROF / "weights" / f"seed{c['seed']}.bin"
                copie = self.tmp / "copie.bin"
                res = subprocess.run([self.tmp / "inf", poids, copie], input=" ".join(map(str, c["pixels"])),
                                     capture_output=True, text=True, check=True)
                *sorties, _ = res.stdout.split()
                self.assertEqual(len(sorties), 10)
                for obtenu, attendu in zip(map(float, sorties), c["outputs"]):
                    self.assertLessEqual(abs(obtenu - attendu), 1e-5 + 1e-4 * abs(attendu))
                self.assertEqual(copie.read_bytes(), poids.read_bytes())

if __name__ == "__main__":
    unittest.main()
