# Analisis de una red social con grafos (AED1, actividad del tema 4)

Estudio de la red ego-Facebook de SNAP (4039 usuarios, 88234 amistades) con dos algoritmos de recorrido
de grafos implementados en C++: **BFS** (grados de separacion) y **DFS** (componentes y robustez).

> Estado: esqueleto inicial. Los algoritmos estan pendientes de implementar.

## Preguntas de investigacion

1. **BFS.** Cuantos grados de separacion hay entre usuarios: distribucion de distancias, media, diametro y diametro efectivo.
2. **DFS.** Como de robusta es la red: tamano de la mayor componente al eliminar usuarios al azar o por mayor grado.

Los resultados se validan contra las estadisticas publicadas por SNAP.

## Requisitos

- `g++` con soporte C++17 y `make` (Linux, macOS o WSL)
- Python 3 (descarga de datos). `matplotlib` y `pandas` para las graficas.

## Reproducir los resultados

```bash
python3 scripts/descargar_datos.py     # descarga y comprueba data/facebook_combined.txt
make                                   # compila ./redsocial
make experimentos                      # genera los CSV en results/
python3 scripts/graficar.py            # genera las figuras en results/
```

Uso directo: `./redsocial <distancias|robustez> data/facebook_combined.txt [opciones]`

## Estructura

```
src/      grafo.*  (lectura, listas de adyacencia)   bfs.*  (A)   dfs.*  (B)   main.cpp
scripts/  descargar_datos.py (A)   graficar.py (B)
docs/     memoria.pdf y registro_ia.md
data/     datos descargados (no se suben a Git)
```

## Reparto del trabajo

| | A | B |
|---|---|---|
| Codigo | `grafo.*` (lector), `bfs.*`, `main.cpp` | `dfs.*` (componentes, ciclos, eliminacion de nodos) |
| Experimentos | Distancias, BFS completo y muestreado | Robustez (aleatorio vs por grado) |
| Python | `descargar_datos.py` | `graficar.py` |
| Memoria | Datos y BFS | DFS y robustez |

Cada uno trabaja en su rama y fusiona con pull request revisado por el otro.

## Formato de resultados

Los subcomandos escriben CSV con cabecera en `results/` (la carpeta se crea con `make experimentos`).

- `results/distancias_histograma.csv`: `distancia,pares`
- `results/robustez.csv`: `estrategia,semilla,porcentaje_eliminado,tam_mayor_componente,num_componentes`

## Datos y referencia

J. McAuley y J. Leskovec. *Learning to Discover Social Circles in Ego Networks*. NIPS, 2012.
Dataset: https://snap.stanford.edu/data/ego-Facebook.html (datos anonimizados; no se intenta reidentificar a nadie).

## Uso de IA

Documentado en [`docs/registro_ia.md`](docs/registro_ia.md).
