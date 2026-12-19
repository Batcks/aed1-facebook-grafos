// Parte A: BFS y grados de separacion.
#pragma once
#include <string>
#include <vector>
#include "grafo.hpp"

// BFS desde `origen`.  Devuelve dist[v] (numero minimo de aristas) o -1 si v no es alcanzable
// (o esta desactivado por la mascara).  Si `origen` esta desactivado, todo es -1.
// Lanza std::out_of_range si origen no esta en 0..n-1.  Coste O(n + m).
std::vector<int> bfs_distancias(const Grafo& g, int origen, const Mascara* activo = nullptr);

struct ResumenDistancias {
    // histograma[d] = numero de pares a distancia d (histograma[0] = 0; tamano diametro + 1).
    //  - todos los pares: pares no ordenados {u,v}, u != v, ambos alcanzables entre si.
    //  - muestreado: pares (origen muestreado, destino): NO es el numero de pares del grafo,
    //    solo sirve para estimar la forma de la distribucion.
    std::vector<long long> histograma;
    double media = 0.0;                  // distancia media sobre pares alcanzables
    int diametro = 0;                    // mayor distancia finita observada (cota inferior si hay muestreo)
    double diametro_efectivo = 0.0;      // percentil 90 con interpolacion lineal (ver bfs.cpp)
    long long pares = 0;                 // suma del histograma
};

// n BFS (todos los vertices activos como origen).  Coste O(n (n + m)).
ResumenDistancias distancias_todos_pares(const Grafo& g, const Mascara* activo = nullptr);

// BFS solo desde k origenes aleatorios distintos (semilla fija para reproducibilidad).
// Si k >= numero de vertices activos equivale a todos los pares.  Lanza std::invalid_argument si k <= 0.
ResumenDistancias distancias_muestreadas(const Grafo& g, int k, unsigned semilla,
                                         const Mascara* activo = nullptr);

// Subcomando "distancias": ./redsocial distancias <fichero> [--muestras K] [--semilla S] [--salida DIR]
//   sin --muestras (o K >= n): todos los pares.  Defecto: semilla 42, salida "results".
// Escribe DIR/distancias_histograma.csv (distancia,pares) y DIR/distancias_resumen.csv (metrica,valor).
int cmd_distancias(const Grafo& g, const std::vector<std::string>& args);