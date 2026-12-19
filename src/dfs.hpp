// Parte B: DFS, componentes, ciclos y robustez.
#pragma once
#include <string>
#include <vector>
#include "grafo.hpp"

// Componentes conexas con DFS.  Devuelve comp[v] en 0..num-1 (o -1 si v esta desactivado).
std::vector<int> componentes_dfs(const Grafo& g, int& num, const Mascara* activo = nullptr);

// Tamano de cada componente (indexado por id de componente).
std::vector<int> tamanos_componentes(const std::vector<int>& comp, int num);

// DFS con deteccion de aristas de retroceso: true si el grafo tiene algun ciclo.
bool tiene_ciclo(const Grafo& g, const Mascara* activo = nullptr);

// Ordenes de eliminacion de vertices para el experimento de robustez.
std::vector<int> orden_aleatorio(int n, unsigned semilla);   // Fisher-Yates propio sobre mt19937
std::vector<int> orden_por_grado(const Grafo& g);            // grado decreciente (desempate: id menor)

// Subcomando "robustez" del programa: escribe CSV en results/.
int cmd_robustez(const Grafo& g, const std::vector<std::string>& args);
