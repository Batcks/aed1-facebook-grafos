#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>
#include "bfs.hpp"
#include "grafo.hpp"

static Grafo construir(int n, const std::vector<std::pair<int, int>>& aristas) {
    Grafo g;
    g.n = n;
    g.m = static_cast<long long>(aristas.size());
    g.ady.assign(n, {});
    for (const auto& [u, v] : aristas) {
        g.ady[u].push_back(v);
        g.ady[v].push_back(u);
    }
    for (auto& l : g.ady) std::sort(l.begin(), l.end());
    return g;
}

static bool casi(double a, double b) { return std::fabs(a - b) < 1e-9; }

int main() {
    const Grafo g = construir(5, {{0, 1}, {1, 2}, {2, 3}, {1, 4}});

    // BFS desde un nodo
    assert((bfs_distancias(g, 0) == std::vector<int>{0, 1, 2, 3, 2}));
    assert((bfs_distancias(g, 1) == std::vector<int>{1, 0, 1, 2, 1}));
    assert((bfs_distancias(g, 3) == std::vector<int>{3, 2, 1, 0, 3}));

    // Todos los pares
    const ResumenDistancias r = distancias_todos_pares(g);
    assert((r.histograma == std::vector<long long>{0, 4, 4, 2}));
    assert(r.pares == 10 && r.diametro == 3);
    assert(casi(r.media, 1.8));
    assert(casi(r.diametro_efectivo, 2.5));

    // Mascara: sin el vertice 1 solo queda el par {2,3}
    const Mascara sin1 = {true, false, true, true, true};
    assert((bfs_distancias(g, 2, &sin1) == std::vector<int>{-1, -1, 0, 1, -1}));
    assert((bfs_distancias(g, 1, &sin1) == std::vector<int>(5, -1)));   // origen desactivado
    const ResumenDistancias rm = distancias_todos_pares(g, &sin1);
    assert((rm.histograma == std::vector<long long>{0, 1}));
    assert(rm.pares == 1 && rm.diametro == 1 && casi(rm.media, 1.0));
    assert(casi(rm.diametro_efectivo, 0.9));

    // Muestreo: reproducible, y k >= n equivale a todos los pares
    const ResumenDistancias s1 = distancias_muestreadas(g, 3, 7);
    const ResumenDistancias s2 = distancias_muestreadas(g, 3, 7);
    assert(s1.pares == 12 && s1.histograma == s2.histograma);   // 3 origenes * 4 destinos
    assert(distancias_muestreadas(g, 10, 7).histograma == r.histograma);

    // Errores
    bool lanzo = false;
    try { bfs_distancias(g, 5); } catch (const std::out_of_range&) { lanzo = true; }
    assert(lanzo);
    lanzo = false;
    try { distancias_muestreadas(g, 0, 1); } catch (const std::invalid_argument&) { lanzo = true; }
    assert(lanzo);

    std::cout << "test_bfs: OK\n";
    return 0;
}