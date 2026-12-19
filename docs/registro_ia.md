# REGISTRO DE USO DE INTELIGENCIA ARTIFICIAL
## 1. Herramientas utilizadas
| Herramienta | Uso principal |
|---|---|
| Claude | Planificación del proyecto (objetivo, preguntas, algoritmos, experimentos, reparto y fases), análisis de las fuentes de la actividad y del dataset, generación del esqueleto del repositorio y asesoramiento sobre su configuración, revisión del script de descarga, propuesta de implementación del lector de grafos y de BFS con sus tests, y ajuste del `.gitignore` |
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

### IA-004 — Revisión de `scripts/descargar_datos.py` y contrato de lectura del grafo
- **Fecha:** No consta la fecha de esta conversación (completar).
- **Integrante:** A (indicado por el propio integrante en la conversación; el contrato de lectura afecta también a B).
- **Herramienta:** Claude (Anthropic). El modelo exacto no consta para todas las intervenciones.
- **Fase:** T3 (T3.1, descarga y comprobación de datos).
- **Objetivo:** Revisar el script de descarga y comprobación del dataset y fijar el formato de lectura del grafo antes de implementar `grafo.*`.
- **Trabajo solicitado a la IA:** A pegó el contenido de `descargar_datos.py` y preguntó si hacía falta algo más.
- **Aportación de la IA:**
  - Valoración general del script (comprueba bucles, duplicados y aristas en ambos sentidos, que condicionan la lectura en C++).
  - Mejoras propuestas: descarga atómica con fichero temporal; captura de errores si el fichero no es un `.gz` válido o si `--fichero` apunta al propio destino (`SameFileError`); comprobación automática contra 4039 nodos y 88234 aristas con código de salida 0/1; protección ante un fichero sin aristas; impresión y fijación del SHA-256 para garantizar la reproducibilidad.
  - Aviso de que las cifras 4039 y 88234 son las publicadas por SNAP y deben confirmarse en su página, y de que solo vale como dato comprobado lo que imprima el script del equipo.
  - Detección de la discrepancia entre el enlace de las instrucciones (`aedumu.github.io`) y el del enunciado del PDF (`aed-umu.github.io`).
  - Propuesta de contrato de lectura para confirmar con B: una arista `u v` por línea, se ignoran líneas vacías y comentarios `#`, grafo no dirigido con cada arista en ambas listas, bucles ignorados, duplicados eliminados, `vector<vector<int>>` con `n` y `m`, y remapeo de ids solo si no son contiguos.
- **Uso de la aportación:** Utilizada parcialmente. El contrato de lectura propuesto sirvió de base para `grafo.*` (IA-005), cuyo test A ejecutó sin errores. No consta qué mejoras concretas del script (descarga atómica, captura de errores, comprobación automática, SHA-256) se aplicaron. El script que A pegó coincide con el entregado en IA-002.
- **Revisión humana:** A revisó el script y lo sometió a revisión de la IA. No consta que B haya confirmado el contrato de lectura. Pendiente.
- **Verificación:**
  - La IA no ejecutó el script en esta intervención ni dio por verificadas las cifras de SNAP.
  - A ejecutó los tests del proyecto (ver IA-005 e IA-006) sin errores y con el comportamiento esperado. Esos tests no ejercitan `descargar_datos.py`.
  - No consta que el equipo haya ejecutado el script con el dataset real ni comparado su salida con las cifras de SNAP. Pendiente.
- **Modificaciones realizadas por los estudiantes:** Ninguna constatada.
- **Archivos afectados:** `scripts/descargar_datos.py` (cambios propuestos; no consta su aplicación).

### IA-005 — Lector de grafos (`grafo.hpp`, `grafo.cpp`) y test
- **Fecha:** No consta la fecha de esta conversación (completar).
- **Integrante:** A (indicado por el propio integrante en la conversación; la interfaz es común con B).
- **Herramienta:** Claude (Anthropic). El modelo exacto no consta para todas las intervenciones.
- **Fase:** T3 (T3.1 y T3.2: lectura y preprocesado del grafo).
- **Objetivo:** Disponer de `leer_grafo`, base de BFS y DFS.
- **Trabajo solicitado a la IA:** A pidió `grafo.hpp` y `grafo.cpp` completados, a partir de las carpetas `src` y `scripts` del proyecto.
- **Aportación de la IA:**
  - `grafo.hpp` con la misma interfaz (campos `n` y `m`, `Mascara`) y el contrato ampliado en comentarios: `n` = id máximo + 1, ids sin aristas quedan como vértices aislados, sin remapeo, bucles y duplicados descartados, errores con `std::runtime_error`, coste O(m log m).
  - `grafo.cpp`: lectura línea a línea, validación de ids, construcción de listas en ambos sentidos, ordenación y eliminación de duplicados. El límite de seguridad `MAX_ID` (100 millones) es una decisión de la IA, no del equipo.
  - `tests/test_grafo.cpp` con casos de comentario, línea vacía, CRLF, arista en ambos sentidos, bucle, duplicado, ids no contiguos y errores de formato, con resultados esperados calculados a mano por la IA (el test escribe ficheros temporales `t1.txt` a `t6.txt` en el directorio actual).
  - Instrucciones de compilación y ejecución, y lista de comprobaciones con el dataset real.
- **Uso de la aportación:** Aceptada. A utilizó el código de `grafo.*` y el test `tests/test_grafo.cpp` y los ejecutó. No consta si se modificó el código. Queda por decidir si `tests/` se incluye en el repositorio, dado que el equipo había decidido no incluir tests ejecutables (IA-002).
- **Revisión humana:** A ejecutó el test. No consta una revisión del código ni de los resultados esperados del test por parte de B. Pendiente.
- **Verificación:**
  - La IA no compiló ni ejecutó el código en esta intervención.
  - A ejecutó `test_grafo`: sin errores, con el comportamiento esperado. Esto confirma que el lector cumple los casos del test (comentarios, línea vacía, CRLF, aristas repetidas en ambos sentidos, bucles, ids no contiguos y errores de formato). No consta la fecha ni la forma exacta de compilación.
  - Pendiente: comprobar con el dataset real que `n` y `m` coinciden con los de `descargar_datos.py`, y si los ids son contiguos (si no lo son habría vértices aislados que afectarían a las medias).
- **Modificaciones realizadas por los estudiantes:** Ninguna constatada.
- **Archivos afectados:** `src/grafo.hpp`, `src/grafo.cpp` y `tests/test_grafo.cpp`. Esta versión del test es distinta de la eliminada en IA-002. Ficheros temporales generados al ejecutar el test: `t1.txt` a `t6.txt`.

### IA-006 — Implementación de BFS y del subcomando `distancias`
- **Fecha:** No consta la fecha de esta conversación (completar).
- **Integrante:** A (indicado por el propio integrante en la conversación).
- **Herramienta:** Claude (Anthropic). El modelo exacto no consta para todas las intervenciones.
- **Fase:** T3 (T3.2 algoritmos; T3.3 salida de resultados en CSV).
- **Objetivo:** Implementar la parte A (BFS y grados de separación) sobre las interfaces ya acordadas.
- **Trabajo solicitado a la IA:** A pidió `bfs.hpp` y `bfs.cpp` implementados teniendo en cuenta `grafo.hpp` y `grafo.cpp`.
- **Aportación de la IA:**
  - `bfs_distancias` con `std::queue` (O(n + m)) y soporte de máscara de vértices activos.
  - `distancias_todos_pares` (n BFS; cada par no ordenado se cuenta dos veces y se divide entre 2; O(n (n + m))).
  - `distancias_muestreadas` con Fisher–Yates parcial propio sobre `mt19937` con semilla fija; con k mayor o igual que el número de vértices equivale a todos los pares. En modo muestreado el histograma cuenta pares (origen, destino) y el diámetro es una cota inferior.
  - Diámetro efectivo como percentil 90 con interpolación lineal. La IA lo presentó como la definición de SNAP, sin verificarlo en la conversación. Es la decisión que quedó pendiente en IA-001.
  - `cmd_distancias` con opciones `--muestras`, `--semilla` y `--salida`, que escribe dos CSV: `distancias_histograma.csv` (`distancia,pares`) y `distancias_resumen.csv` (`metri# Registro de uso de IA

Solo se registran las aportaciones relevantes (no cada pregunta trivial).
Para cada una: que se pidio, que se obtuvo, que se modifico y como se verifico.

| Fecha | Autor | Herramienta | Que se pidio | Que se obtuvo | Que modificamos / como lo verificamos |
|---|---|---|---|---|---|
| 2026-12-19 | A y B | Claude | Plan del proyecto, reparto y esqueleto del repositorio | Plan por fases, estructura de carpetas, interfaces `.hpp` | Revisamos y aceptamos el alcance (BFS + DFS) |
ca,valor`). Esto separa en dos ficheros lo que el reparto describía como un único CSV, por decisión de la IA.
  - Comentarios ampliados en `bfs.hpp` (las firmas no cambian).
  - `tests/test_bfs.cpp` con un grafo de 5 nodos construido a mano y resultados esperados calculados a mano por la IA (10 pares, media 1,8, diámetro 3, diámetro efectivo 2,5), además de máscara, muestreo reproducible y errores.
  - Instrucciones de compilación, de prueba extremo a extremo y de ejecución sobre el dataset real.
- **Uso de la aportación:** Aceptada. A utilizó el código de `bfs.*` y el test `tests/test_bfs.cpp` y los ejecutó. No consta si se modificó el código.
- **Revisión humana:** A ejecutó el test. No consta una revisión del código por parte de B. Pendiente confirmar con B las decisiones señaladas abajo.
- **Verificación:**
  - La IA indicó expresamente que no compiló ni ejecutó el código; los resultados esperados del test son cálculos manuales suyos.
  - A ejecutó `test_bfs`: sin errores, con el comportamiento esperado. Esto confirma que el código coincide con las distancias, el histograma, la media, el diámetro y el diámetro efectivo calculados a mano para el grafo de 5 nodos, y con los casos de máscara, muestreo reproducible y errores. No consta la fecha ni la forma exacta de compilación.
  - No consta la ejecución del programa sobre el dataset real. Pendiente: contrastar diámetro y diámetro efectivo con los publicados por SNAP (leídos en su página), comprobar `pares` frente a n(n−1)/2 para saber si el grafo es conexo, comprobar que `--muestras` mayor o igual que n coincide con todos los pares sobre el dataset, y medir el tiempo del cálculo exacto antes de decidir si hace falta muestrear.
- **Decisiones abiertas:** Confirmar con B la definición del diámetro efectivo y el formato de los dos CSV (y reflejarlo en la sección "Formato de resultados" del README). Sigue sin confirmarse la versión de C++ y el uso de la STL (el código usa C++17, la STL y `std::filesystem`).
- **Modificaciones realizadas por los estudiantes:** Ninguna constatada.
- **Archivos afectados:** `src/bfs.hpp`, `src/bfs.cpp` y `tests/test_bfs.cpp`. Salidas previstas al ejecutar el programa: `results/distancias_histograma.csv` y `results/distancias_resumen.csv` (no consta que se hayan generado).

### IA-007 — Ajuste del `.gitignore` para ficheros generados
- **Fecha:** No consta la fecha de esta conversación (completar).
- **Integrante:** A (indicado por el propio integrante en la conversación).
- **Herramienta:** Claude (Anthropic). El modelo exacto no consta para todas las intervenciones.
- **Fase:** T3 (configuración del repositorio).
- **Objetivo:** Evitar que se suban al repositorio los ficheros generados al compilar y ejecutar el proyecto y sus pruebas.
- **Trabajo solicitado a la IA:** Modificar el `.gitignore` para excluir lo generado en la ejecución normal del proyecto y de las pruebas.
- **Aportación de la IA:** Nuevas reglas para `results/`, los ejecutables de test `/test_grafo` y `/test_bfs`, y los ficheros temporales `/t[1-6].txt` que crea `test_grafo`. Advirtió de que un `.gitignore` no deja de rastrear ficheros ya añadidos (hay que usar `git rm --cached`), de que ignorar `results/` obliga a regenerar los resultados con `make experimentos`, y de que `tests/` no se ignora por ser código fuente.
- **Uso de la aportación:** No consta si se aplicó el `.gitignore` propuesto. Los ficheros que cubre (ejecutables de test y `t1.txt` a `t6.txt`) son los que genera la ejecución de los tests que A realizó (IA-005 e IA-006).
- **Revisión humana:** No consta. Pendiente.
- **Verificación:** La IA no la probó. A ejecutó los tests, pero no consta que se haya comprobado con `git status` o `git check-ignore -v` que los ficheros generados queden ignorados. Pendiente.
- **Modificaciones realizadas por los estudiantes:** Ninguna constatada.
- **Archivos afectados:** `.gitignore` (cambio propuesto; no consta su aplicación).

[Duplicar este bloque para cada aportación relevante: IA-008, IA-009...]
## 3. Resumen del uso de IA por fases
- **T1 — Objetivo y planificación:** Claude propuso el objetivo, las preguntas de investigación, los experimentos, la arquitectura, el reparto y el plan por fases (IA-001). El equipo redujo el alcance a BFS y DFS con un experimento de robustez.
- **T2 — Selección y estudio de datos:** Claude resumió las características del dataset ego-Facebook a partir de la página de SNAP y señaló limitaciones (muestra de encuestados, egos conectados a todos sus amigos). La verificación con los datos descargados está pendiente (IA-001).
- **T3 — Preprocesamiento, algoritmos y visualización:** Claude generó el esqueleto del repositorio, las interfaces comunes y un script de descarga y comprobación de datos (IA-002), y asesoró sobre su configuración (IA-003). Después revisó el script de descarga (IA-004) y propuso el lector de grafos con su test (IA-005), BFS con el subcomando `distancias` y su test (IA-006) y el ajuste del `.gitignore` (IA-007). A ejecutó los tests de `grafo.*` y `bfs.*` sin errores. Siguen pendientes la ejecución sobre el dataset real y la revisión por B. DFS sigue sin implementar según esta conversación.
- **T4 — Experimentación y conclusiones:** Sin uso de IA registrado hasta la fecha.
- **T5 — Documentación:** Claude redactó el README inicial y una plantilla de registro dentro del esqueleto (IA-002). Queda pendiente la memoria y actualizar el README con el formato de los dos CSV (IA-006).
## 4. Verificación y responsabilidad
Estado provisional, a actualizar cuando se implementen los algoritmos y se ejecuten los experimentos.
- **Hecho:** el equipo tomó las decisiones de alcance y reparto (IA-001) y eliminó del esqueleto los tests y la carpeta de resultados (IA-002). Claude compiló el esqueleto y probó la lógica del script con datos ficticios. El miembro A ejecutó `test_grafo` y `test_bfs` (IA-005 e IA-006) sin errores y con el comportamiento esperado, lo que confirma que `grafo.*` y `bfs.*` cumplen los casos de prueba, incluidas las distancias del grafo de 5 nodos calculadas a mano.
- **Pendiente:** ejecutar el script de descarga con el dataset real, ejecutar el programa sobre ese dataset y contrastar los resultados de nuestras implementaciones con las estadísticas de SNAP.
- **Pendiente:** describir en este apartado las pruebas y procedimientos reales realizados por el equipo (fecha, comandos y entorno de las ejecuciones de A), y registrar las aportaciones de IA no verificadas o descartadas.
- **Pendiente (IA-004 a IA-007):** revisión por B del código de `grafo.*` y `bfs.*`; comprobar que `n` y `m` sobre el dataset coinciden con la salida de `descargar_datos.py`; confirmar con B el contrato de lectura, la definición del diámetro efectivo y el formato de los CSV; comprobar el `.gitignore` con `git status`.
## 5. Resumen final
- **Herramientas utilizadas:** Claude. No consta el uso de otras.
- **Tareas en las que se utilizó IA:** Análisis de las fuentes, definición del alcance y del plan, reparto de tareas, generación del esqueleto del repositorio y asesoramiento sobre su configuración, revisión del script de descarga, propuesta de implementación del lector de grafos y de BFS con sus tests, y ajuste del `.gitignore`.
- **Código generado o asistido por IA:** El esqueleto del repositorio: interfaces `.hpp`, stubs `.cpp`, `main.cpp`, `Makefile`, `scripts/descargar_datos.py` y `scripts/graficar.py` (stub). Además `src/grafo.*`, `src/bfs.*` (incluido `cmd_distancias`), `tests/test_grafo.cpp` y `tests/test_bfs.cpp`, cuyos tests ejecutó A sin errores. DFS no está implementado según esta conversación.
- **Revisión y modificaciones del equipo:** Reducción del alcance a dos algoritmos, asignación de roles, decisión de repositorio público, eliminación de `tests/` y `results/`, y ejecución de los tests de `grafo.*` y `bfs.*` por A. El resto de la revisión está pendiente de documentar.
- **Métodos de verificación:** Ejecutados por A: `test_grafo` y `test_bfs` (grafos pequeños con resultados calculados a mano, como el de 5 nodos). Previstos y pendientes: comparación con las estadísticas de SNAP sobre el dataset real y `assert` internos adicionales.
- **Limitaciones o errores detectados:**
  - La IA no pudo probar la descarga real del dataset.
  - Solo leyó el README del repositorio de ejemplo, no su código.
  - Las cifras derivadas (grado medio, número ciclomático) y las hipótesis no están verificadas con los datos.
  - Quedan pendientes dos decisiones técnicas: STL y versión de C++, y confirmación de la definición del diámetro efectivo propuesta en IA-006.
  - Los tests de IA-005 e IA-006 pasaron, pero no consta su ejecución sobre el dataset real, y la equivalencia del diámetro efectivo propuesto con el de SNAP no está verificada.
  - El dataset es una muestra sesgada de Facebook, por lo que las conclusiones no se pueden generalizar.