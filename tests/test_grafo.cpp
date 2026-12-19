#include <cassert>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include "grafo.hpp"

static void escribir(const char* ruta, const std::string& txt) {
    std::ofstream(ruta, std::ios::binary) << txt;
}

static bool lanza(const char* ruta) {
    try { leer_grafo(ruta); } catch (const std::runtime_error&) { return true; }
    return false;
}

int main() {
    // Aristas unicas: 0-1, 1-2, 3-4  ->  n=5, m=3
    escribir("t1.txt", "# comentario\n0 1\r\n1 0\n\n1 2\n2 2\n3 4\n3 4\n");
    Grafo g = leer_grafo("t1.txt");
    assert(g.n == 5 && g.m == 3);
    assert((g.ady[0] == std::vector<int>{1}));
    assert((g.ady[1] == std::vector<int>{0, 2}));
    assert((g.ady[2] == std::vector<int>{1}));
    assert((g.ady[3] == std::vector<int>{4}));
    assert((g.ady[4] == std::vector<int>{3}));

    // Ids no contiguos: el 1 queda aislado
    escribir("t2.txt", "0 2\n");
    g = leer_grafo("t2.txt");
    assert(g.n == 3 && g.m == 1 && g.ady[1].empty());

    // Errores
    escribir("t3.txt", "0 x\n");  assert(lanza("t3.txt"));   // id no numerico
    escribir("t4.txt", "5\n");    assert(lanza("t4.txt"));   // falta un id
    escribir("t5.txt", "-1 2\n"); assert(lanza("t5.txt"));   // id negativo
    escribir("t6.txt", "# solo comentarios\n"); assert(lanza("t6.txt"));  // sin aristas
    assert(lanza("no_existe.txt"));

    std::cout << "test_grafo: OK\n";
    return 0;
}