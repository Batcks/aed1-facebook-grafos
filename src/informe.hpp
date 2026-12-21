// Resumen en lenguaje claro de los resultados (no cambia los calculos ni los CSV).
// Se muestra por pantalla y se guarda en DIR/*_explicado.txt.
#pragma once
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include "bfs.hpp"
#include "grafo.hpp"

inline void publicar_informe(const std::string& texto, const std::string& ruta) {
    std::ofstream f(ruta);
    if (!f) throw std::runtime_error("no se puede escribir " + ruta);
    f << texto;
    std::cout << texto << "(Este resumen se ha guardado en " << ruta << ")\n";
}

inline void informe_distancias(const Grafo& g, const ResumenDistancias& r, bool muestreado,
                               long long origenes, const std::string& dir) {
    std::ostringstream t;
    t << std::fixed << std::setprecision(1);
    t << "\n===== EN PALABRAS SENCILLAS: ¿a cuántos pasos están los usuarios? =====\n";
    t << "La red tiene " << g.n << " usuarios y " << g.m << " amistades";
    t << " (cada usuario tiene " << 2.0 * g.m / g.n << " amigos de media).\n";
    t << "Un \"paso\" es una amistad: 1 paso = son amigos; 2 pasos = tienen un amigo en común.\n";
    if (muestreado)
        t << "OJO: es una ESTIMACIÓN, mirando solo desde " << origenes << " usuarios elegidos al azar.\n";
    if (r.pares == 0) {
        t << "Ningún usuario está conectado con otro.\n";
        publicar_informe(t.str(), dir + "/distancias_explicado.txt");
        return;
    }

    t << "\nDe cada 100 parejas de usuarios conectados, están a:\n";
    long long acum = 0;
    std::size_t pasos90 = 0;
    for (std::size_t d = 1; d < r.histograma.size(); ++d) {
        const double pct = 100.0 * r.histograma[d] / r.pares;
        t << std::setw(4) << d << (d == 1 ? " paso  " : " pasos ") << std::setw(5) << pct << "  "
          << std::string(static_cast<std::size_t>(pct / 2 + 0.5), '#') << "\n";
        acum += r.histograma[d];
        if (pasos90 == 0 && acum * 10 >= r.pares * 9) pasos90 = d;
    }

    t << std::setprecision(2);
    t << "\nConclusiones:\n";
    t << "- De media, dos usuarios están a " << r.media << " pasos.\n";
    t << "- Al menos 9 de cada 10 parejas están a " << pasos90 << " pasos o menos.\n";
    t << "- La pareja más alejada " << (muestreado ? "que se ha encontrado " : "")
      << "está a " << r.diametro << " pasos.\n";

    const long long n = g.n;
    const long long posibles = muestreado ? origenes * (n - 1) : n * (n - 1) / 2;
    if (r.pares == posibles)
        t << "- Desde " << (muestreado ? "los usuarios mirados" : "cualquier usuario")
          << " se puede llegar a todos los demás a través de amistades.\n";
    else
        t << "- Hay " << posibles - r.pares << " parejas sin ninguna cadena de amistades que las una.\n";

    publicar_informe(t.str(), dir + "/distancias_explicado.txt");
}

// Lee DIR/robustez.csv (ya cerrado) y lo resume en una tabla.
inline void informe_robustez(const Grafo& g, const std::string& dir, int grupos_original,
                             bool hay_ciclo) {
    struct Suma { double mayor = 0, grupos = 0; int veces = 0; };
    std::map<int, Suma> azar, populares;   // clave: porcentaje eliminado

    std::ifstream csv(dir + "/robustez.csv");
    if (!csv) throw std::runtime_error("no se puede leer " + dir + "/robustez.csv");
    std::string linea;
    std::getline(csv, linea);              // cabecera
    while (std::getline(csv, linea)) {
        std::istringstream ss(linea);
        std::string estrategia, semilla, p, mayor, num;
        std::getline(ss, estrategia, ',');
        std::getline(ss, semilla, ',');
        std::getline(ss, p, ',');
        std::getline(ss, mayor, ',');
        std::getline(ss, num, ',');
        Suma& s = (estrategia == "aleatorio" ? azar : populares)[std::stoi(p)];
        s.mayor += std::stod(mayor);
        s.grupos += std::stod(num);
        ++s.veces;
    }

    std::ostringstream t;
    t << std::fixed;
    t << "\n===== EN PALABRAS SENCILLAS: ¿qué pasa si hay usuarios que se van? =====\n";
    t << "Un \"grupo\" son usuarios que pueden llegar unos a otros a través de amistades.\n";
    t << "Red original: " << grupos_original << " grupo(s). "
      << (hay_ciclo ? "Hay" : "No hay") << " círculos de amistad (ciclos).\n";
    t << "\n\"Mayor\"  = usuarios en el grupo más grande\n";
    t << "\"%\"      = qué parte de los usuarios que QUEDAN está en ese grupo\n";
    t << "\"Grupos\" = en cuántos trozos queda la red (un usuario aislado cuenta como grupo)\n\n";
    t << "  Se van          | Usuarios al azar (media) | Los que más amigos tienen\n";
    t << "    %  usuarios   |  Mayor      %    Grupos  |  Mayor      %    Grupos\n";

    int ultimo = 0;
    double pct_azar = 0, pct_populares = 0;
    for (const auto& [p, a] : azar) {
        const Suma& b = populares.at(p);
        const long long fuera = static_cast<long long>(p) * g.n / 100;
        const double quedan = static_cast<double>(g.n - fuera);
        ultimo = p;
        pct_azar = 100.0 * a.mayor / a.veces / quedan;
        pct_populares = 100.0 * b.mayor / b.veces / quedan;
        t << std::setprecision(0) << std::setw(5) << p << std::setw(8) << fuera << "     | "
          << std::setw(6) << a.mayor / a.veces << std::setprecision(1)
          << std::setw(8) << pct_azar << std::setw(9) << a.grupos / a.veces << "  | "
          << std::setprecision(0) << std::setw(6) << b.mayor / b.veces << std::setprecision(1)
          << std::setw(8) << pct_populares << std::setw(9) << b.grupos / b.veces << "\n";
    }

    t << std::setprecision(1);
    t << "\nConclusión: si se va el " << ultimo << " % de los usuarios, el grupo principal reúne al "
      << pct_azar << " % de los que quedan\ncuando se van al azar, y al " << pct_populares
      << " % cuando se van los que más amigos tienen.\n";

    publicar_informe(t.str(), dir + "/robustez_explicado.txt");
}
