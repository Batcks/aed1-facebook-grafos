// Punto de entrada unico.  Solo despacha a cmd_distancias (A) o cmd_robustez (B);
// cada persona edita sus propios ficheros y no hace falta tocar este.
#include <exception>
#include <iostream>
#include <string>
#include <vector>
#include "bfs.hpp"
#include "dfs.hpp"
#include "grafo.hpp"

static void uso() {
    std::cerr << "Uso: ./redsocial <distancias|robustez> <fichero_aristas> [opciones]\n";
}

int main(int argc, char** argv) {
    if (argc < 3) { uso(); return 1; }
    const std::string cmd = argv[1];
    const std::vector<std::string> args(argv + 3, argv + argc);
    try {
        Grafo g = leer_grafo(argv[2]);
        if (cmd == "distancias") return cmd_distancias(g, args);
        if (cmd == "robustez")   return cmd_robustez(g, args);
        uso();
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
