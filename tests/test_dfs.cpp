// Pruebas de src/dfs.cpp (parte de B).
//
// Compilar (desde la raiz del repo):
//   g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Isrc src/grafo.cpp src/dfs.cpp tests/test_dfs.cpp -o test_dfs
// Ejecutar (el argumento es la carpeta data/processed generada por preprocesar.py):
//   ./test_dfs ruta/a/data/processed
//
// Valores esperados de componentes: calculados en Python (scipy) sobre los mismos
// ficheros ego_<id>_sin_ego.graph, de forma independiente a este codigo.
#include "dfs.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

static int fallos = 0;
static int comprobaciones = 0;

#define CHECK(cond, msg)                                                        \
    do {                                                                        \
        ++comprobaciones;                                                       \
        if (!(cond)) {                                                          \
            ++fallos;                                                           \
            std::cerr << "FALLO: " << msg << "  (" #cond ")\n";                 \
        }                                                                       \
    } while (0)

static Grafo camino4() {
    Grafo g;
    g.n = 4;
    g.ady = {{1}, {0, 2}, {1, 3}, {2}};
    g.m = 3;
    return g;
}

static int num_componentes(const Grafo& g, const Mascara* activo = nullptr) {
    int num = 0;
    componentes_dfs(g, num, activo);
    return num;
}

static void pruebas_4_nodos() {
    Grafo a = camino4();
    CHECK(num_componentes(a) == 1, "camino 0-1-2-3: 1 componente");
    CHECK(!tiene_ciclo(a), "camino 0-1-2-3: sin ciclo");

    Grafo c = camino4();
    c.ady[0].push_back(3);
    c.ady[3].push_back(0);
    c.m = 4;
    CHECK(tiene_ciclo(c), "anillo 0-1-2-3-0: con ciclo");

    Mascara sin1 = {true, false, true, true};
    int num = 0;
    std::vector<int> comp = componentes_dfs(a, num, &sin1);
    CHECK(num == 2, "camino sin el nodo 1: 2 componentes");
    CHECK(comp[1] == -1, "nodo eliminado queda con etiqueta -1");
    CHECK(comp[2] == comp[3] && comp[0] != comp[2], "{2,3} juntos y 0 aparte");

    Mascara todos_fuera(4, false);
    CHECK(num_componentes(a, &todos_fuera) == 0, "todos eliminados: 0 componentes");
    Mascara sin3 = {true, true, true, false};
    CHECK(!tiene_ciclo(c, &sin3), "anillo sin el nodo 3: sin ciclo");

    Grafo vacio;
    CHECK(num_componentes(vacio) == 0, "grafo vacio: 0 componentes");

    Grafo aislados;
    aislados.n = 3;
    aislados.ady = {{}, {}, {}};
    CHECK(num_componentes(aislados) == 3, "3 nodos aislados: 3 componentes");
}

static void pruebas_ordenes(const Grafo& g) {
    std::vector<int> o1 = orden_aleatorio(g.n, 42);
    std::vector<int> o2 = orden_aleatorio(g.n, 42);
    std::vector<int> o3 = orden_aleatorio(g.n, 43);
    CHECK(o1 == o2, "orden_aleatorio: misma semilla, mismo orden");
    CHECK(o1 != o3, "orden_aleatorio: semillas distintas, ordenes distintos");
    std::vector<int> ord = o1;
    std::sort(ord.begin(), ord.end());
    bool perm = (int)ord.size() == g.n;
    for (int i = 0; perm && i < g.n; ++i) perm = (ord[i] == i);
    CHECK(perm, "orden_aleatorio es una permutacion de 0..n-1");

    std::vector<int> og = orden_por_grado(g);
    bool bien = (int)og.size() == g.n;
    for (int i = 1; bien && i < g.n; ++i) {
        const size_t ga = g.ady[og[i - 1]].size(), gb = g.ady[og[i]].size();
        bien = (ga > gb) || (ga == gb && og[i - 1] < og[i]);
    }
    CHECK(bien, "orden_por_grado: grado descendente y desempate por id ascendente");
}

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "data/processed";

    pruebas_4_nodos();

    const std::vector<std::pair<int, int>> esperados = {
        {0, 5}, {107, 1}, {348, 1}, {414, 2}, {686, 1},
        {698, 3}, {1684, 4}, {1912, 2}, {3437, 2}, {3980, 4}};
    for (const auto& e : esperados) {
        const std::string ruta = dir + "/egos/ego_" + std::to_string(e.first) + "_sin_ego.graph";
        try {
            Grafo g = leer_grafo(ruta);
            int c = num_componentes(g);
            std::cout << "ego " << e.first << " sin ego: n=" << g.n << " m=" << g.m
                      << " componentes=" << c << " (esperadas " << e.second << ")\n";
            CHECK(c == e.second, "componentes de " + ruta);
            // Un grafo tiene ciclo si y solo si m > n - c
            CHECK(tiene_ciclo(g) == (g.m > g.n - c), "tiene_ciclo coherente con m > n - c en " + ruta);
        } catch (const std::exception& ex) {
            ++fallos;
            std::cerr << "FALLO: no se pudo leer " << ruta << ": " << ex.what() << "\n";
        }
    }

    const std::string ruta_full = dir + "/facebook_combined.graph";
    try {
        Grafo g = leer_grafo(ruta_full);
        std::cout << "red completa: n=" << g.n << " m=" << g.m << "\n";
        CHECK(g.n == 4039, "red completa: 4039 nodos");
        CHECK(g.m == 88234, "red completa: 88234 aristas");
        int c = num_componentes(g);
        CHECK(c == 1, "red completa: 1 componente");
        CHECK(tiene_ciclo(g), "red completa: con ciclo");
        CHECK(g.m - g.n + c == 84196, "aristas fuera del bosque DFS = m - n + c = 84196");
        pruebas_ordenes(g);

        // Con k nodos eliminados, los tamanos de las componentes suman n - k
        std::vector<int> og = orden_por_grado(g);
        for (int k : {40, 403, 1211}) {
            Mascara activo(g.n, true);
            for (int i = 0; i < k; ++i) activo[og[i]] = false;
            int num = 0;
            std::vector<int> comp = componentes_dfs(g, num, &activo);
            std::vector<int> tam = tamanos_componentes(comp, num);
            long long suma = 0;
            for (int t : tam) suma += t;
            CHECK(suma == g.n - k, "suma de tamanos = n - k para k=" + std::to_string(k));
        }
    } catch (const std::exception& ex) {
        ++fallos;
        std::cerr << "FALLO: no se pudo leer " << ruta_full << ": " << ex.what() << "\n";
    }

    std::cout << comprobaciones << " comprobaciones, " << fallos << " fallos\n";
    std::cout << (fallos == 0 ? "test_dfs: OK\n" : "test_dfs: FALLOS\n");
    return fallos == 0 ? 0 : 1;
}
