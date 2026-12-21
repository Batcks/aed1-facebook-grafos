#include "bfs.hpp"
#include "informe.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <stdexcept>
#include <string>

namespace {

inline bool esta_activo(const Mascara* activo, int v) {
    return activo == nullptr || (*activo)[v];
}

void comprobar_mascara(const Grafo& g, const Mascara* activo) {
    if (activo != nullptr && static_cast<int>(activo->size()) != g.n)
        throw std::invalid_argument("la mascara debe tener tamano n");
}

// BFS con cola; reutiliza el vector dist para no reservar memoria en cada llamada.
void bfs_en(const Grafo& g, int origen, const Mascara* activo, std::vector<int>& dist) {
    dist.assign(g.n, -1);
    if (!esta_activo(activo, origen)) return;
    std::queue<int> cola;
    dist[origen] = 0;
    cola.push(origen);
    while (!cola.empty()) {
        const int u = cola.front();
        cola.pop();
        for (int v : g.ady[u]) {
            if (dist[v] == -1 && esta_activo(activo, v)) {
                dist[v] = dist[u] + 1;
                cola.push(v);
            }
        }
    }
}

// Suma al histograma las distancias d >= 1 de un BFS (ignora el propio origen y los -1).
void acumular(const std::vector<int>& dist, int origen, std::vector<long long>& hist) {
    for (int v = 0; v < static_cast<int>(dist.size()); ++v) {
        const int d = dist[v];
        if (v == origen || d <= 0) continue;
        const std::size_t pos = static_cast<std::size_t>(d);
        if (pos >= hist.size()) hist.resize(pos + 1, 0);
        ++hist[pos];
    }
}

// Diametro efectivo: menor d tal que la fraccion acumulada F(d) de pares a distancia <= d
// alcanza q, con interpolacion lineal entre F(d-1) y F(d) (F(0) = 0).
// Es la definicion interpolada que usa SNAP; sin interpolar seria simplemente el menor d con F(d) >= q.
double diametro_efectivo(const std::vector<long long>& hist, long long pares, double q = 0.9) {
    double previo = 0.0;
    long long acum = 0;
    for (std::size_t d = 1; d < hist.size(); ++d) {
        acum += hist[d];
        const double f = static_cast<double>(acum) / static_cast<double>(pares);
        if (f >= q) return static_cast<double>(d - 1) + (q - previo) / (f - previo);
        previo = f;
    }
    return static_cast<double>(hist.size() - 1);
}

ResumenDistancias resumir(std::vector<long long> hist) {
    ResumenDistancias r;
    long long pares = 0, suma = 0;
    for (std::size_t d = 1; d < hist.size(); ++d) {
        pares += hist[d];
        suma += static_cast<long long>(d) * hist[d];
        if (hist[d] > 0) r.diametro = static_cast<int>(d);
    }
    hist.resize(static_cast<std::size_t>(r.diametro) + 1);
    r.histograma = std::move(hist);
    r.pares = pares;
    if (pares > 0) {
        r.media = static_cast<double>(suma) / static_cast<double>(pares);
        r.diametro_efectivo = diametro_efectivo(r.histograma, pares);
    }
    return r;
}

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

}  // namespace

// BFS desde un origen.  Coste O(n + m).
std::vector<int> bfs_distancias(const Grafo& g, int origen, const Mascara* activo) {
    if (origen < 0 || origen >= g.n)
        throw std::out_of_range("bfs_distancias: origen fuera de rango");
    comprobar_mascara(g, activo);
    std::vector<int> dist;
    bfs_en(g, origen, activo, dist);
    return dist;
}

// n BFS.  Cada par no ordenado {u,v} se cuenta dos veces (desde u y desde v): se divide entre 2.
// Coste O(n (n + m)).
ResumenDistancias distancias_todos_pares(const Grafo& g, const Mascara* activo) {
    comprobar_mascara(g, activo);
    std::vector<long long> hist(1, 0);
    std::vector<int> dist;
    for (int s = 0; s < g.n; ++s) {
        if (!esta_activo(activo, s)) continue;
        bfs_en(g, s, activo, dist);
        acumular(dist, s, hist);
    }
    for (long long& x : hist) x /= 2;
    return resumir(std::move(hist));
}

// k BFS desde origenes aleatorios distintos.  Coste O(k (n + m)).
// Fisher-Yates parcial propio sobre mt19937 (el generador esta fijado por el estandar,
// las distribuciones de <random> no, por eso no se usa uniform_int_distribution ni shuffle).
ResumenDistancias distancias_muestreadas(const Grafo& g, int k, unsigned semilla,
                                         const Mascara* activo) {
    if (k <= 0) throw std::invalid_argument("distancias_muestreadas: k debe ser > 0");
    comprobar_mascara(g, activo);

    std::vector<int> candidatos;
    for (int v = 0; v < g.n; ++v)
        if (esta_activo(activo, v)) candidatos.push_back(v);
    if (k >= static_cast<int>(candidatos.size())) return distancias_todos_pares(g, activo);

    std::mt19937 rng(semilla);
    for (int i = 0; i < k; ++i) {
        const std::size_t resto = candidatos.size() - static_cast<std::size_t>(i);
        const std::size_t j = static_cast<std::size_t>(i) + rng() % resto;
        std::swap(candidatos[i], candidatos[j]);
    }

    std::vector<long long> hist(1, 0);
    std::vector<int> dist;
    for (int i = 0; i < k; ++i) {
        bfs_en(g, candidatos[i], activo, dist);
        acumular(dist, candidatos[i], hist);   // pares (origen, destino): sin dividir entre 2
    }
    return resumir(std::move(hist));
}

int cmd_distancias(const Grafo& g, const std::vector<std::string>& args) {
    long long muestras = 0;
    unsigned semilla = 42;
    std::string dir = "results";

    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string& a = args[i];
        auto valor = [&]() -> const std::string& {
            if (i + 1 >= args.size()) throw std::invalid_argument("falta el valor de " + a);
            return args[++i];
        };
        if (a == "--muestras") {
            muestras = a_entero(valor(), a);
            if (muestras < 0 || muestras > std::numeric_limits<int>::max())
                throw std::invalid_argument("--muestras fuera de rango");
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

    const bool muestreado = muestras > 0 && muestras < g.n;
    const ResumenDistancias r =
        muestreado ? distancias_muestreadas(g, static_cast<int>(muestras), semilla)
                   : distancias_todos_pares(g);
    const long long origenes = muestreado ? muestras : g.n;

    std::filesystem::create_directories(dir);
    const std::string ruta_hist = dir + "/distancias_histograma.csv";
    const std::string ruta_res = dir + "/distancias_resumen.csv";

    std::ofstream h(ruta_hist);
    if (!h) throw std::runtime_error("no se puede escribir " + ruta_hist);
    h << "distancia,pares\n";
    for (std::size_t d = 1; d < r.histograma.size(); ++d) h << d << "," << r.histograma[d] << "\n";

    std::ofstream s(ruta_res);
    if (!s) throw std::runtime_error("no se puede escribir " + ruta_res);
    s << std::fixed << std::setprecision(6);
    s << "metrica,valor\n";
    s << "vertices," << g.n << "\n";
    s << "aristas," << g.m << "\n";
    s << "modo," << (muestreado ? "muestreado" : "todos") << "\n";
    s << "origenes," << origenes << "\n";
    if (muestreado) s << "semilla," << semilla << "\n";
    s << "pares," << r.pares << "\n";
    s << "media," << r.media << "\n";
    s << "diametro," << r.diametro << "\n";
    s << "diametro_efectivo," << r.diametro_efectivo << "\n";

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Grafo: n=" << g.n << " m=" << g.m << "\n";
    if (muestreado)
        std::cout << "Modo: muestreado (" << origenes << " BFS, semilla " << semilla << ")\n";
    else
        std::cout << "Modo: todos los pares (" << origenes << " BFS)\n";
    std::cout << "Pares considerados: " << r.pares << "\n";
    std::cout << "Distancia media: " << r.media << "\n";
    std::cout << "Diametro: " << r.diametro << (muestreado ? " (cota inferior)" : "") << "\n";
    std::cout << "Diametro efectivo (p90 interpolado): " << r.diametro_efectivo << "\n";
    std::cout << "Escrito " << ruta_hist << " y " << ruta_res << "\n";
    informe_distancias(g, r, muestreado, origenes, dir);
    return 0;
}