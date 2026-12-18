"""Correction de student-materials/debug_update.py : tous les paramètres sont mis à jour."""
def update(theta, gradient, eta):
    if len(theta) != len(gradient):
        raise ValueError("theta et gradient doivent avoir la même longueur")
    return [t - eta * g for t, g in zip(theta, gradient)]
