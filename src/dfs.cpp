#include "dfs.hpp"
#include "informe.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

void comprobar_mascara(const Grafo& g, const Mascara* activo) {
    if (activo != nullptr && static_cast<int>(activo->size()) != g.n)
        throw std::invalid_argument("la mascara debe tener tamano n");
}

// Convierte el valor de una opcion a entero; lanza std::invalid_argument si no es un numero.
long long a_entero(const std::string& s, const std::string& opcion) {
    std::size_t pos = 0;
    long long x = 0;
    try {
        x = std::stoll(s, &pos);
    } catch (const std::exception&) {
        pos = 0;
    }
    if (pos == 0 || pos != s.size())
        throw std::invalid_argument("valor no valido para " + opcion + ": '" + s + "'");
    return x;
}

bool esta_activo(int v, const Mascara* activo) {
    return activo == nullptr ||
           (v >= 0 && v < static_cast<int>(activo->size()) && (*activo)[v]);
}

void dfs_componente(int inicio,
                    const Grafo& g,
                    const Mascara* activo,
                    int id_comp,
                    std::vector<int>& comp) {
    std::vector<int> pila;
    pila.push_back(inicio);
    comp[inicio] = id_comp;

    while (!pila.empty()) {
        const int u = pila.back();
        pila.pop_back();

        for (int v : g.ady[u]) {
            if (!esta_activo(v, activo)) continue;
            if (comp[v] == -1) {
                comp[v] = id_comp;
                pila.push_back(v);
            }
        }
    }
}

bool dfs_ciclo_desde(int inicio,
                     const Grafo& g,
                     const Mascara* activo,
                     std::vector<int>& estado) {
    // 0 = no visitado, 1 = en pila activa, 2 = terminado
    struct Frame {
        int u;
        int padre;
        std::size_t idx;
    };

    std::vector<Frame> pila;
    estado[inicio] = 1;
    pila.push_back({inicio, -1, 0});

    while (!pila.empty()) {
        Frame& fr = pila.back();
        const int u = fr.u;

        if (fr.idx < g.ady[u].size()) {
            const int v = g.ady[u][fr.idx++];
            if (!esta_activo(v, activo)) continue;
            if (v == fr.padre) continue;
            if (estado[v] == 1) return true;
            if (estado[v] == 0) {
                estado[v] = 1;
                pila.push_back({v, u, 0});
            }
        } else {
            estado[u] = 2;
            pila.pop_back();
        }
    }
    return false;
}

}  // namespace

std::vector<int> componentes_dfs(const Grafo& g, int& num, const Mascara* activo) {
    comprobar_mascara(g, activo);
    std::vector<int> comp(g.n, -1);
    num = 0;

    for (int v = 0; v < g.n; ++v) {
        if (!esta_activo(v, activo)) continue;
        if (comp[v] == -1) {
            dfs_componente(v, g, activo, num, comp);
            ++num;
        }
    }
    return comp;
}

std::vector<int> tamanos_componentes(const std::vector<int>& comp, int num) {
    std::vector<int> tam(num, 0);
    for (int c : comp) {
        if (c >= 0 && c < num) {
            ++tam[c];
        }
    }
    return tam;
}

bool tiene_ciclo(const Grafo& g, const Mascara* activo) {
    comprobar_mascara(g, activo);
    std::vector<int> estado(g.n, 0);
    for (int v = 0; v < g.n; ++v) {
        if (!esta_activo(v, activo)) continue;
        if (estado[v] == 0) {
            if (dfs_ciclo_desde(v, g, activo, estado)) {
                return true;
            }
        }
    }
    return false;
}

// Fisher-Yates propio sobre mt19937.  El generador esta fijado por el estandar y las
// distribuciones de <random> no, por eso no se usa uniform_int_distribution ni shuffle
// (asi el resultado es el mismo con cualquier compilador y biblioteca estandar).
std::vector<int> orden_aleatorio(int n, unsigned semilla) {
    std::vector<int> orden(n);
    std::iota(orden.begin(), orden.end(), 0);

    std::mt19937 rng(semilla);
    for (int i = n - 1; i > 0; --i) {
        const int j = static_cast<int>(rng() % static_cast<unsigned>(i + 1));
        std::swap(orden[i], orden[j]);
    }
    return orden;
}

std::vector<int> orden_por_grado(const Grafo& g) {
    std::vector<int> orden(g.n);
    std::iota(orden.begin(), orden.end(), 0);

    std::sort(orden.begin(), orden.end(), [&g](int a, int b) {
        const std::size_t ga = g.ady[a].size();
        const std::size_t gb = g.ady[b].size();
        if (ga != gb) return ga > gb;
        return a < b;
    });
    return orden;
}

int cmd_robustez(const Grafo& g, const std::vector<std::string>& args) {
    long long repeticiones = 20;
    unsigned semilla = 42;
    std::string dir = "results";

    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string& a = args[i];
        auto valor = [&]() -> const std::string& {
            if (i + 1 >= args.size()) throw std::invalid_argument("falta el valor de " + a);
            return args[++i];
        };
        if (a == "--repeticiones") {
            repeticiones = a_entero(valor(), a);
            if (repeticiones <= 0 || repeticiones > 100000)
                throw std::invalid_argument("--repeticiones fuera de rango");
        } else if (a == "--semilla") {
            const long long s = a_entero(valor(), a);
            if (s < 0 || s > static_cast<long long>(std::numeric_limits<unsigned>::max()))
                throw std::invalid_argument("--semilla fuera de rango");
            semilla = static_cast<unsigned>(s);
        } else if (a == "--salida") {
            dir = valor();
        } else {
            throw std::invalid_argument("opcion desconocida: " + a);
        }
    }

    std::filesystem::create_directories(dir);
    const std::string ruta = dir + "/robustez.csv";
    std::ofstream out(ruta);
    if (!out) throw std::runtime_error("no se puede escribir " + ruta);
    out << "estrategia,semilla,porcentaje_eliminado,tam_mayor_componente,num_componentes\n";

    // El 0 % es la red original, como punto de referencia.
    const int porcentajes[] = {0, 1, 2, 5, 10, 20, 30};

    // Elimina los primeros k vertices de `orden` (k = porcentaje * n / 100, entero) y mide
    // la mayor componente y el numero de componentes de lo que queda.
    auto evaluar = [&](const std::string& estrategia, const std::string& campo_semilla,
                       const std::vector<int>& orden) {
        for (int p : porcentajes) {
            const int k = static_cast<int>(static_cast<long long>(p) * g.n / 100);
            Mascara activo(g.n, true);
            for (int i = 0; i < k; ++i) activo[orden[i]] = false;

            int num = 0;
            const std::vector<int> comp = componentes_dfs(g, num, &activo);
            const std::vector<int> tam = tamanos_componentes(comp, num);
            const int mayor = tam.empty() ? 0 : *std::max_element(tam.begin(), tam.end());

            out << estrategia << "," << campo_semilla << "," << p << "," << mayor << "," << num << "\n";
        }
    };

    for (long long r = 0; r < repeticiones; ++r) {
        const unsigned s = semilla + static_cast<unsigned>(r);
        evaluar("aleatorio", std::to_string(s), orden_aleatorio(g.n, s));
    }
    // Ataque estatico: los grados se calculan una sola vez sobre el grafo original.
    // Es determinista, asi que la semilla va vacia.
    evaluar("mayor_grado", "", orden_por_grado(g));

    int componentes_original = 0;
    componentes_dfs(g, componentes_original);

    std::cout << "Grafo: n=" << g.n << " m=" << g.m << "\n";
    std::cout << "Red original: " << componentes_original << " componente(s) conexa(s), "
              << (tiene_ciclo(g) ? "con" : "sin") << " ciclos\n";
    std::cout << "Robustez: " << repeticiones << " repeticiones aleatorias (semilla " << semilla
              << ") y ataque por mayor grado\n";
    std::cout << "Escrito " << ruta << "\n";
    out.close();   // para que el CSV este completo antes de leerlo
    informe_robustez(g, dir, componentes_original, tiene_ciclo(g));
    return 0;
}