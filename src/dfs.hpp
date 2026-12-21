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

// Subcomando "robustez": ./redsocial robustez <fichero> [--repeticiones R] [--semilla S] [--salida DIR]
//   Muestra las componentes y si hay ciclos en la red original.  Elimina el 0 (referencia), 1, 2, 5,
//   10, 20 y 30 % de los vertices con dos estrategias: aleatoria (R repeticiones
//   con semillas S, S+1, ..., S+R-1) y por mayor grado (una sola pasada; los grados se calculan una
//   vez sobre el grafo original).  Defecto: R = 20, S = 42, salida "results".
// Escribe DIR/robustez.csv (estrategia,semilla,porcentaje_eliminado,tam_mayor_componente,num_componentes);
// la semilla va vacia en "mayor_grado" porque es determinista.
int cmd_robustez(const Grafo& g, const std::vector<std::string>& args);