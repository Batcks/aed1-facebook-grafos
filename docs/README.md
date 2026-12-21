# Analisis de una red social con grafos (AED1, actividad del tema 4)

Estudio de la red ego-Facebook de SNAP (4039 usuarios, 88234 amistades) con dos algoritmos de recorrido
de grafos implementados en C++: **BFS** (grados de separacion) y **DFS** (componentes y robustez).

## Preguntas de investigacion

1. **BFS.** Cuantos grados de separacion hay entre usuarios: distribucion de distancias, media, diametro y diametro efectivo.
2. **DFS.** Como de robusta es la red: tamano de la mayor componente al eliminar usuarios al azar o por mayor grado.

Los resultados se validan contra las estadisticas publicadas por SNAP.

## Requisitos

- `g++` con soporte C++17 y `make` (Linux, macOS o WSL). El nucleo en C++ solo usa la biblioteca estandar.
- Python 3.9 o superior, con conexion a Internet la primera vez (descarga del dataset e instalacion de paquetes).
- Paquetes de Python (solo para las graficas): `matplotlib` y `pandas`, listados en `requirements.txt`.
  `scripts/descargar_datos.py` no necesita ningun paquete externo.

## Reproducir los resultados

Desde la raiz del repositorio:

```bash
# 1. Entorno virtual de Python (recomendado, evita tocar el Python del sistema)
python3 -m venv .venv
source .venv/bin/activate              # Windows (PowerShell): .venv\Scripts\Activate.ps1
pip install -r requirements.txt

# 2. Datos, compilacion y experimentos
python3 scripts/descargar_datos.py     # descarga y comprueba data/facebook_combined.txt
make                                   # compila ./redsocial
make test                              # compila y ejecuta test_grafo, test_bfs y test_dfs
make experimentos                      # genera los CSV en results/

# 3. Figuras
python3 scripts/graficar.py            # genera las figuras en results/
```

Si no hay acceso a Internet, descargar `facebook_combined.txt.gz` manualmente desde SNAP y usar
`python3 scripts/descargar_datos.py --fichero RUTA/facebook_combined.txt.gz`.

Uso directo: `./redsocial <distancias|robustez> data/facebook_combined.txt [opciones]`

Los experimentos usan semillas fijas, por lo que dos ejecuciones producen los mismos CSV.

## Estructura

```
src/      grafo.*  (lectura, listas de adyacencia)   bfs.*  (A)   dfs.*  (B)   main.cpp
scripts/  descargar_datos.py (A)   graficar.py (B)
tests/    test_grafo.cpp, test_bfs.cpp, test_dfs.cpp  (pruebas; `make test`, ejecutar desde la raiz)
docs/     memoria.pdf, README.md y registro_ia.md
data/     datos descargados (no se suben a Git)
results/  CSV y figuras generados (se crea con `make experimentos`)
requirements.txt   dependencias de Python
```

## Reparto del trabajo

| | A | B |
|---|---|---|
| Codigo | `grafo.*` (lector), `bfs.*`, `main.cpp` | `dfs.*` (componentes, ciclos, eliminacion de nodos) |
| Experimentos | Distancias, BFS completo y muestreado | Robustez (aleatorio vs por grado) |
| Python | `descargar_datos.py` | `graficar.py` |
| Memoria | Datos y BFS | DFS y robustez |

Las decisiones importantes y la integracion del codigo ha sido mayormente realizada por A. Todo lo relacionado con el repositorio en GitHub (creacion, configuracion, subida de ficheros y mantenimiento) ha sido realizado por A. B ha trabajado sobre una copia local y ha entregado su parte a A para su inclusión en el repositorio.

## Formato de resultados

Los subcomandos escriben CSV con cabecera en `results/` (la carpeta se crea con `make experimentos`).

- `results/distancias_histograma.csv`: `distancia,pares`
- `results/distancias_resumen.csv`: `metrica,valor`, con las métricas `vertices`, `aristas`, `modo`, `origenes`, `semilla` (solo en modo muestreado), `pares`, `media`, `diametro` y `diametro_efectivo`
- `results/robustez.csv`: `estrategia,semilla,porcentaje_eliminado,tam_mayor_componente,num_componentes`
- `results/muestreo/`: los mismos dos CSV de distancias, calculados con BFS desde 400 origenes (semilla 42)

## Datos y referencia

J. McAuley y J. Leskovec. *Learning to Discover Social Circles in Ego Networks*. NIPS, 2012.
Dataset: https://snap.stanford.edu/data/ego-Facebook.html (datos anonimizados; no se intenta reidentificar a nadie).

## Uso de IA

Documentado en [`registro_ia.md`](registro_ia.md).