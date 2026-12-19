// Grafo no dirigido y no ponderado.  Interfaz comun A/B: no cambiar sin avisar.
#pragma once
#include <string>
#include <vector>

struct Grafo {
    int n = 0;                           // numero de vertices (ids 0..n-1)
    long long m = 0;                     // numero de aristas (cada una contada una vez)
    std::vector<std::vector<int>> ady;   // listas de adyacencia, ordenadas, sin duplicados ni bucles
};

// Mascara de vertices activos: activo[v] == true  ->  el vertice v esta presente.
// Todos los recorridos reciben `const Mascara* activo`; nullptr significa "todos activos".
using Mascara = std::vector<bool>;

// Lee un fichero de aristas "u v" (una por linea; lineas que empiezan por '#' se ignoran).
// Debe eliminar duplicados y bucles y ordenar las listas.  Lanza std::runtime_error si falla.
// Responsable: A
Grafo leer_grafo(const std::string& ruta);
