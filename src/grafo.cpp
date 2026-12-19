#include "grafo.hpp"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

// Limite de seguridad: evita reservar memoria enorme si el fichero tiene un id absurdo.
constexpr long long MAX_ID = 100000000;

int leer_id(const std::string& token, long long num_linea) {
    std::size_t pos = 0;
    long long x = 0;
    try {
        x = std::stoll(token, &pos);
    } catch (const std::exception&) {
        pos = 0;
    }
    if (pos == 0 || pos != token.size())
        throw std::runtime_error("linea " + std::to_string(num_linea) +
                                 ": id no valido '" + token + "'");
    if (x < 0 || x > MAX_ID)
        throw std::runtime_error("linea " + std::to_string(num_linea) +
                                 ": id fuera de rango " + std::to_string(x));
    return static_cast<int>(x);
}

}  // namespace

Grafo leer_grafo(const std::string& ruta) {
    std::ifstream f(ruta);
    if (!f) throw std::runtime_error("no se puede abrir el fichero: " + ruta);

    // 1) Leer todas las aristas tal cual y calcular el id maximo.
    std::vector<std::pair<int, int>> aristas;
    int max_id = -1;
    std::string linea;
    long long num_linea = 0;
    while (std::getline(f, linea)) {
        ++num_linea;
        std::istringstream ss(linea);          // '>>' ignora espacios y '\r' final
        std::string a, b;
        if (!(ss >> a)) continue;              // linea vacia
        if (a[0] == '#') continue;             // comentario
        if (!(ss >> b))
            throw std::runtime_error("linea " + std::to_string(num_linea) +
                                     ": se esperaban dos ids");
        const int u = leer_id(a, num_linea);
        const int v = leer_id(b, num_linea);
        aristas.emplace_back(u, v);
        max_id = std::max({max_id, u, v});
    }
    if (aristas.empty())
        throw std::runtime_error("el fichero no contiene aristas: " + ruta);

    // 2) Construir listas de adyacencia (ambos sentidos, sin bucles).
    Grafo g;
    g.n = max_id + 1;
    g.ady.assign(g.n, {});
    for (const auto& [u, v] : aristas) {
        if (u == v) continue;
        g.ady[u].push_back(v);
        g.ady[v].push_back(u);
    }

    // 3) Ordenar y eliminar duplicados; contar aristas (cada una aparece en 2 listas).
    long long suma_grados = 0;
    for (auto& lista : g.ady) {
        std::sort(lista.begin(), lista.end());
        lista.erase(std::unique(lista.begin(), lista.end()), lista.end());
        suma_grados += static_cast<long long>(lista.size());
    }
    g.m = suma_grados / 2;
    return g;
}