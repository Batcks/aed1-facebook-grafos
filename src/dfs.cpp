#include "dfs.hpp"
#include <iostream>
#include <stdexcept>

// TODO(B): DFS (iterativo con std::stack o recursivo).  Coste O(n + m).
std::vector<int> componentes_dfs(const Grafo&, int&, const Mascara*) {
    throw std::runtime_error("componentes_dfs no implementado");
}

std::vector<int> tamanos_componentes(const std::vector<int>&, int) {
    throw std::runtime_error("tamanos_componentes no implementado");
}

bool tiene_ciclo(const Grafo&, const Mascara*) {
    throw std::runtime_error("tiene_ciclo no implementado");
}

std::vector<int> orden_aleatorio(int, unsigned) {
    throw std::runtime_error("orden_aleatorio no implementado");
}

std::vector<int> orden_por_grado(const Grafo&) {
    throw std::runtime_error("orden_por_grado no implementado");
}

int cmd_robustez(const Grafo&, const std::vector<std::string>&) {
    std::cerr << "robustez: no implementado\n";
    return 1;
}
