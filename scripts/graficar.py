#!/usr/bin/env python3
"""Lee los CSV de results/ y genera las figuras (PNG) en results/.  Responsable: B.

Uso:  python3 scripts/graficar.py      (despues de `make experimentos`)

Entradas (formato definido en docs/README.md, "Formato de resultados"):
  results/distancias_histograma.csv   distancia,pares
  results/distancias_resumen.csv      metrica,valor
  results/robustez.csv                estrategia,semilla,porcentaje_eliminado,
                                      tam_mayor_componente,num_componentes
Salidas:
  results/distancias_histograma.png   % de pares de usuarios por distancia
  results/robustez.png                mayor componente frente al % de nodos eliminados

Requiere: pip install matplotlib   (solo usa la biblioteca estandar de Python y matplotlib)
"""
import csv
import sys
from collections import defaultdict
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

RESULTADOS = Path(__file__).resolve().parent.parent / "results"


def leer_csv(nombre: str) -> list:
    ruta = RESULTADOS / nombre
    if not ruta.exists():
        raise SystemExit(f"Falta {ruta}. Ejecuta antes `make experimentos`.")
    with ruta.open(newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def figura_distancias() -> Path:
    filas = leer_csv("distancias_histograma.csv")
    resumen = {r["metrica"]: r["valor"] for r in leer_csv("distancias_resumen.csv")}
    dist = [int(r["distancia"]) for r in filas]
    pares = [int(r["pares"]) for r in filas]
    total = sum(pares)
    porcentaje = [100.0 * p / total for p in pares]

    fig, ax = plt.subplots(figsize=(7, 4.2))
    ax.bar(dist, porcentaje, color="#3b8a5a")
    for d, p in zip(dist, porcentaje):
        ax.text(d, p + 0.5, f"{p:.1f}%", ha="center", fontsize=8)
    if "media" in resumen:
        media = float(resumen["media"])
        ax.axvline(media, color="k", linestyle="--", label=f"media = {media:.2f}")
        ax.legend()
    modo = resumen.get("modo", "todos")
    ax.set_title("Grados de separación" + (" (BFS muestreado)" if modo == "muestreado" else ""))
    ax.set_xlabel("distancia mínima (número de amistades)")
    ax.set_ylabel("% de pares de usuarios")
    fig.tight_layout()
    salida = RESULTADOS / "distancias_histograma.png"
    fig.savefig(salida, dpi=150)
    plt.close(fig)
    return salida


def figura_robustez() -> Path:
    aleatorio = defaultdict(list)   # porcentaje -> [tam_mayor de cada repeticion]
    grado = {}                      # porcentaje -> tam_mayor
    for r in leer_csv("robustez.csv"):
        p = int(r["porcentaje_eliminado"])
        tam = int(r["tam_mayor_componente"])
        if r["estrategia"].strip() == "aleatorio":
            aleatorio[p].append(tam)
        else:
            grado[p] = tam

    ps = sorted(aleatorio)
    medias = [sum(aleatorio[p]) / len(aleatorio[p]) for p in ps]
    minimos = [min(aleatorio[p]) for p in ps]
    maximos = [max(aleatorio[p]) for p in ps]

    fig, ax = plt.subplots(figsize=(7.5, 4.6))
    ax.fill_between(ps, minimos, maximos, color="#1f77b4", alpha=0.2,
                    label="aleatorio: mínimo-máximo")
    ax.plot(ps, medias, marker="o", linewidth=2, color="#1f77b4",
            label=f"aleatorio: media de {len(aleatorio[ps[0]])} repeticiones")
    pg = sorted(grado)
    ax.plot(pg, [grado[p] for p in pg], marker="s", linewidth=2, color="#d97706",
            label="mayor grado (ataque estático)")
    ax.set_title("Robustez frente a la eliminación de nodos")
    ax.set_xlabel("nodos eliminados (%)")
    ax.set_ylabel("tamaño de la mayor componente conexa")
    ax.set_xticks(ps)
    ax.grid(True, linestyle="--", alpha=0.5)
    ax.legend()
    fig.tight_layout()
    salida = RESULTADOS / "robustez.png"
    fig.savefig(salida, dpi=150)
    plt.close(fig)
    return salida


def main() -> int:
    for f in (figura_distancias, figura_robustez):
        print("Guardada", f())
    return 0


if __name__ == "__main__":
    sys.exit(main())
