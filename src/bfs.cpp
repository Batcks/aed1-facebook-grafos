#include "bfs.hpp"
#include <iostream>
#include <stdexcept>

// TODO(A): implementar con std::queue<int>.  Coste O(n + m).
std::vector<int> bfs_distancias(const Grafo&, int, const Mascara*) {
    throw std::runtime_error("bfs_distancias no implementado");
}

// TODO(A): n BFS, acumular histograma de distancias.  Coste O(n (n + m)).
ResumenDistancias distancias_todos_pares(const Grafo&, const Mascara*) {
    throw std::runtime_error("distancias_todos_pares no implementado");
}

// TODO(A): igual que la anterior pero con k origenes aleatorios.
ResumenDistancias distancias_muestreadas(const Grafo&, int, unsigned, const Mascara*) {
    throw std::runtime_error("distancias_muestreadas no implementado");
}

int cmd_distancias(const Grafo&, const std::vector<std::string>&) {
    std::cerr << "distancias: no implementado\n";
    return 1;
}
