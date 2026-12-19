// Parte A: BFS y grados de separacion.
#pragma once
#include <string>
#include <vector>
#include "grafo.hpp"

// BFS desde `origen`.  Devuelve dist[v] (numero minimo de aristas) o -1 si v no es alcanzable
// (o esta desactivado por la mascara).
std::vector<int> bfs_distancias(const Grafo& g, int origen, const Mascara* activo = nullptr);

struct ResumenDistancias {
    std::vector<long long> histograma;   // histograma[d] = numero de pares (no ordenados) a distancia d
    double media = 0.0;                  // distancia media sobre pares alcanzables
    int diametro = 0;
    double diametro_efectivo = 0.0;      // percentil 90 (definicion exacta: pendiente de acordar)
    long long pares = 0;                 // pares considerados
};

// n BFS (todos los vertices como origen).
ResumenDistancias distancias_todos_pares(const Grafo& g, const Mascara* activo = nullptr);

// BFS solo desde k origenes aleatorios (semilla fija para reproducibilidad).
ResumenDistancias distancias_muestreadas(const Grafo& g, int k, unsigned semilla,
                                         const Mascara* activo = nullptr);

// Subcomando "distancias" del programa: escribe CSV en results/.
int cmd_distancias(const Grafo& g, const std::vector<std::string>& args);
