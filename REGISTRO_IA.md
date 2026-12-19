# REGISTRO DE USO DE INTELIGENCIA ARTIFICIAL
## 1. Herramientas utilizadas
| Herramienta | Uso principal |
|---|---|
| Claude | Planificación del proyecto (objetivo, preguntas, algoritmos, experimentos, reparto y fases), análisis de las fuentes de la actividad y del dataset, generación del esqueleto del repositorio y asesoramiento sobre su configuración |
| ChatGPT | No consta su uso en este registro (completar si el equipo lo utilizó) |
| Otras | No consta su uso en este registro (completar si procede) |
## 2. Registro de aportaciones relevantes
### IA-001 — Definición del objetivo, alcance y plan de trabajo
- **Fecha:** 2026-12-19
- **Integrante:** A (conversación mantenida por A; la aportación afecta a ambos integrantes)
- **Herramienta:** Claude (Anthropic). El modelo exacto no consta para todas las intervenciones.
- **Fase:** T1 y T2
- **Objetivo:** Definir el objetivo concreto de la investigación sobre la red Facebook Social Circles de SNAP, las preguntas a responder, los algoritmos adecuados al nivel de AED1, los experimentos, una arquitectura sencilla en C++, el reparto de trabajo entre dos integrantes y un plan por fases.
- **Trabajo solicitado a la IA:** Analizar la hoja de la actividad, el ejemplo 2.2 de la página de ejemplos de AED1, el dataset de SNAP y el repositorio de ejemplo de caminos mínimos en Murcia, y proponer un plan sin programar. Después, reducir el proyecto a dos algoritmos fáciles de implementar por falta de tiempo.
- **Aportación de la IA:**
  - Resumen de los requisitos de la hoja y de las estadísticas publicadas por SNAP, leídas directamente de las páginas.
  - Observación de que, según esas estadísticas, tres de los seis problemas del ejemplo 2.2 (componentes, alcanzabilidad y existencia de ciclos) tienen respuesta casi trivial en este dataset.
  - Propuesta de objetivo y preguntas de investigación centradas en grados de separación, cohesión local, puntos de articulación y robustez.
  - Tabla de funcionalidades con su coste teórico y seis experimentos relacionados con los criterios de la rúbrica.
  - Advertencia sobre el sesgo de muestreo del dataset (encuestados y egos conectados con todos sus amigos).
  - Arquitectura de carpetas, reparto en dos roles (A y B) y plan por fases con fechas.
  - Plan reducido a BFS (grados de separación) y DFS (componentes y robustez al eliminar usuarios al azar o por mayor grado), con Tarjan como extensión opcional.
  - Valores derivados por la IA a partir de las cifras de SNAP: grado medio ≈ 43,7 y número ciclomático 84.196. No se han calculado sobre los datos.
  - Detección de erratas en los enlaces del fichero de instrucciones (`aedumu`, `egoFacebook`).
- **Uso de la aportación:** Utilizada parcialmente. El equipo confirmó el alcance reducido a BFS y DFS con el experimento de robustez, dejando Tarjan fuera salvo que sobre tiempo. Confirmó también que B hace DFS (y A, distancias) y que el repositorio será público. Quedan sin responder dos decisiones planteadas por la IA: uso de la STL y versión de C++ (la IA asumió C++17 con la STL), y definición exacta del diámetro efectivo. El resto de propuestas del plan amplio (Floyd–Warshall, comparación con otras redes, coloración) no se incorpora al alcance.
- **Revisión humana:** El equipo revisó el plan y tomó las decisiones indicadas arriba. No consta revisión por parte de B de esta aportación.
- **Verificación:**
  - Comprobado por la IA: lectura de la página de ejemplos, de la página de SNAP y del README del repositorio de Murcia (no se leyó su código fuente).
  - Pendiente: contrastar con los datos descargados las cifras de SNAP (4.039 nodos, 88.234 aristas, una sola componente, triángulos, clustering, diámetro 8 y diámetro efectivo 4,7) y los valores derivados.
  - Pendiente: comprobar qué dice `readme-Ego.txt` sobre los egos y si hay aristas repetidas, en ambos sentidos o bucles.
  - Las hipótesis (distribución de grados con cola larga, el ataque dirigido degrada más rápido que el fallo aleatorio) no están verificadas.
- **Modificaciones realizadas por los estudiantes:** Reducción del alcance a dos algoritmos y asignación de roles (A: distancias con BFS; B: robustez con DFS).
- **Archivos afectados:** Ninguno directamente (es una aportación de planificación; su resultado se refleja en la estructura de IA-002).

### IA-002 — Esqueleto del repositorio y primer código
- **Fecha:** 2026-12-19
- **Integrante:** A (conversación mantenida por A; el esqueleto es de uso común para A y B)
- **Herramienta:** Claude (Anthropic). El modelo exacto no consta.
- **Fase:** T3 (y T5 en lo relativo al README inicial)
- **Objetivo:** Disponer de la estructura del repositorio, las interfaces comunes entre A y B y un punto de partida compilable para subirlo a GitHub.
- **Trabajo solicitado a la IA:** Resumir las funciones del proyecto y el reparto entre A y B, y entregar un zip con la carpeta `aed1-facebook-grafos` con la estructura propuesta.
- **Aportación de la IA:**
  - Esqueleto con Makefile, `.gitignore`, README y plantilla de registro de IA.
  - Interfaces en C++: `Grafo` (listas de adyacencia, `n`, `m`), `Mascara` de vértices activos, y firmas de las funciones de BFS (`bfs_distancias`, `distancias_todos_pares`, `distancias_muestreadas`, `cmd_distancias`) y de DFS (`componentes_dfs`, `tamanos_componentes`, `tiene_ciclo`, `orden_aleatorio`, `orden_por_grado`, `cmd_robustez`).
  - `main.cpp` que solo despacha a los subcomandos.
  - Los algoritmos están sin implementar (stubs que lanzan error o devuelven 1).
  - `scripts/descargar_datos.py` funcional (descarga, descompresión y comprobación de formato), `scripts/graficar.py` como stub.
  - Cinco grafos pequeños de prueba con resultados esperados calculados por la IA y un test mínimo (ambos eliminados después por el equipo).
- **Uso de la aportación:** Aceptada con modificaciones. El equipo eliminó las carpetas `results/` y `tests/` y decidió no incluir tests ejecutables en el repositorio. Consultó si podía borrar los `.gitkeep` (no consta si lo hizo). Manifestó la intención de subir el esqueleto a GitHub, sin constancia de que ya esté subido.
- **Revisión humana:** El equipo revisó la estructura y decidió qué carpetas conservar. No consta una revisión del contenido de las interfaces `.hpp` ni del script de descarga por parte de A ni de B.
- **Verificación:**
  - Realizada por la IA en su entorno: compilación con `g++ -std=c++17 -Wall -Wextra -Wpedantic` sin avisos; `make test` fallaba como se esperaba al no estar implementado `leer_grafo`; prueba de la lógica de comprobación del script con un fichero falso de 5 líneas.
  - No probado: la descarga real del dataset desde SNAP (el entorno de la IA no tenía acceso a ese dominio). La compilación y ejecución en el equipo del equipo tampoco constan. Pendiente.
- **Modificaciones realizadas por los estudiantes:** Eliminación de `results/` y `tests/`. Pendiente de confirmar si se borraron los `.gitkeep` y si se actualizó el README.
- **Archivos afectados:** `README.md`, `Makefile`, `.gitignore`, `src/grafo.hpp`, `src/grafo.cpp`, `src/bfs.hpp`, `src/bfs.cpp`, `src/dfs.hpp`, `src/dfs.cpp`, `src/main.cpp`, `scripts/descargar_datos.py`, `scripts/graficar.py`, `docs/registro_ia.md`, `data/.gitkeep`, `docs/.gitkeep`. Entregados y luego eliminados por el equipo: `tests/README.md`, `tests/test_grafo.cpp`, `tests/grafos/*.txt` (k4, estrella5, camino5, ciclo6, dos_componentes) y `results/.gitkeep`.

### IA-003 — Ajustes de configuración del repositorio y orientación sobre los primeros pasos
- **Fecha:** 2026-12-19
- **Integrante:** A (conversación mantenida por A)
- **Herramienta:** Claude (Anthropic). El modelo exacto no consta.
- **Fase:** T3
- **Objetivo:** Mantener el repositorio coherente tras eliminar `tests/` y `results/`, preparar el primer commit y saber por dónde empezar la implementación.
- **Trabajo solicitado a la IA:** Explicar qué hace el Makefile tras esos cambios, qué son los `.gitkeep`, qué hacer con la sección "Formato de resultados" del README, qué debe contener el `.gitignore` y cuál es el primer paso de A y de B.
- **Aportación de la IA:**
  - Diagnóstico de qué objetivos del Makefile dejan de funcionar (`make test`) o fallarán más adelante (`make experimentos` sin `results/`), y una versión corregida con `mkdir -p results`.
  - Contenido propuesto para el `.gitignore` y explicación de los `.gitkeep`.
  - Recomendación de conservar el formato de CSV como contrato entre A y B, con un ejemplo.
  - Estrategia de verificación sin tests ejecutables: contrastar contra las estadísticas de SNAP, comprobar a mano grafos pequeños y añadir `assert` internos.
  - Orientación sobre los primeros pasos: A ejecuta el script de descarga y escribe `leer_grafo`; B implementa `componentes_dfs` iterativo con soporte de máscara.
- **Uso de la aportación:** No consta qué parte se ha aplicado. La decisión de no incluir tests ejecutables es del equipo.
- **Revisión humana:** Pendiente de confirmar.
- **Verificación:** La IA no ejecutó el Makefile modificado propuesto (se basa en el Makefile que sí compiló, IA-002, sin el objetivo `test`). Las verificaciones sugeridas (comparación con SNAP, comprobaciones a mano, `assert`) están pendientes de realizar y de documentar en la memoria.
- **Modificaciones realizadas por los estudiantes:** Pendiente de completar.
- **Archivos afectados:** `Makefile`, `README.md` y `.gitignore` (cambios propuestos; no consta su aplicación).
[Duplicar este bloque para cada aportación relevante: IA-004, IA-005...]
## 3. Resumen del uso de IA por fases
- **T1 — Objetivo y planificación:** Claude propuso el objetivo, las preguntas de investigación, los experimentos, la arquitectura, el reparto y el plan por fases (IA-001). El equipo redujo el alcance a BFS y DFS con un experimento de robustez.
- **T2 — Selección y estudio de datos:** Claude resumió las características del dataset ego-Facebook a partir de la página de SNAP y señaló limitaciones (muestra de encuestados, egos conectados a todos sus amigos). La verificación con los datos descargados está pendiente (IA-001).
- **T3 — Preprocesamiento, algoritmos y visualización:** Claude generó el esqueleto del repositorio, las interfaces comunes y un script de descarga y comprobación de datos (IA-002), y asesoró sobre su configuración (IA-003). Los algoritmos BFS y DFS siguen sin implementar según esta conversación.
- **T4 — Experimentación y conclusiones:** Sin uso de IA registrado hasta la fecha.
- **T5 — Documentación:** Claude redactó el README inicial y una plantilla de registro dentro del esqueleto (IA-002). Queda pendiente la memoria.
## 4. Verificación y responsabilidad
Estado provisional, a actualizar cuando se implementen los algoritmos y se ejecuten los experimentos.
- **Hecho:** el equipo tomó las decisiones de alcance y reparto (IA-001) y eliminó del esqueleto los tests y la carpeta de resultados (IA-002). Por su parte, Claude compiló el esqueleto y probó la lógica del script con datos ficticios.
- **Pendiente:** ejecutar el script de descarga con el dataset real, compilar y ejecutar el proyecto en el equipo del equipo, y contrastar los resultados de nuestras implementaciones con las estadísticas de SNAP.
- **Pendiente:** describir en este apartado las pruebas y procedimientos reales realizados por el equipo, y registrar las aportaciones de IA no verificadas o descartadas.
## 5. Resumen final
- **Herramientas utilizadas:** Claude. No consta el uso de otras.
- **Tareas en las que se utilizó IA:** Análisis de las fuentes, definición del alcance y del plan, reparto de tareas, generación del esqueleto del repositorio y asesoramiento sobre su configuración.
- **Código generado o asistido por IA:** Hasta la fecha, el esqueleto del repositorio: interfaces `.hpp`, stubs `.cpp`, `main.cpp`, `Makefile`, `scripts/descargar_datos.py` y `scripts/graficar.py` (stub). Los algoritmos BFS y DFS no están implementados según esta conversación.
- **Revisión y modificaciones del equipo:** Reducción del alcance a dos algoritmos, asignación de roles, decisión de repositorio público y eliminación de `tests/` y `results/`. El resto de la revisión está pendiente de documentar.
- **Métodos de verificación:** Previstos: comparación con las estadísticas de SNAP, comprobaciones a mano sobre grafos pequeños y `assert` internos. Ninguno consta como ejecutado por el equipo.
- **Limitaciones o errores detectados:**
  - La IA no pudo probar la descarga real del dataset.
  - Solo leyó el README del repositorio de ejemplo, no su código.
  - Las cifras derivadas (grado medio, número ciclomático) y las hipótesis no están verificadas con los datos.
  - Quedan pendientes dos decisiones técnicas: STL y versión de C++, y definición del diámetro efectivo.
  - El dataset es una muestra sesgada de Facebook, por lo que las conclusiones no se pueden generalizar.