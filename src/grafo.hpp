// Grafo no dirigido y no ponderado.  Interfaz comun A/B: no cambiar sin avisar.
#pragma once
#include <string>
#include <vector>

struct Grafo {
    int n = 0;                           // numero de vertices (ids 0..n-1)
    long long m = 0;                     // numero de aristas no dirigidas (cada una contada una vez)
    std::vector<std::vector<int>> ady;   // listas de adyacencia, ordenadas, sin duplicados ni bucles
};

// Mascara de vertices activos: activo[v] == true  ->  el vertice v esta presente.
// Todos los recorridos reciben `const Mascara* activo`; nullptr significa "todos activos".
using Mascara = std::vector<bool>;

// Lee un fichero de aristas "u v" (una por linea; lineas vacias o que empiezan por '#' se ignoran).
// Contrato:
//  - n = (id maximo) + 1.  Si los ids no son contiguos, los ids sin aristas quedan como
//    vertices aislados (grado 0); no se remapea nada.
//  - Cada arista se inserta en ambas listas; se descartan bucles y duplicados
//    (incluida la arista repetida en sentido contrario); las listas quedan ordenadas.
//  - Lanza std::runtime_error si no se puede abrir el fichero, si una linea es invalida,
//    si hay ids negativos o demasiado grandes, o si no hay ninguna arista.
// Coste: O(m log m) por la ordenacion de las listas.
// Responsable: A
Grafo leer_grafo(const std::string& ruta);