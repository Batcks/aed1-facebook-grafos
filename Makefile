CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic
BUILD    := build
DATOS    := data/facebook_combined.txt

SRC := src/grafo.cpp src/bfs.cpp src/dfs.cpp
OBJ := $(SRC:src/%.cpp=$(BUILD)/%.o)

.PHONY: all descargar experimentos test clean

all: redsocial

redsocial: $(OBJ) $(BUILD)/main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD)/%.o: src/%.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

descargar:
	python3 scripts/descargar_datos.py

# Regenera todos los CSV de results/ (pendiente de definir los parametros finales)
experimentos: redsocial
	@mkdir -p results
	./redsocial distancias $(DATOS)
	./redsocial distancias $(DATOS) --muestras 400 --semilla 42 --salida results/muestreo
	./redsocial robustez $(DATOS)

test: test_grafo test_bfs test_dfs
	./test_grafo
	./test_bfs
	./test_dfs $(DATOS)

test_grafo: tests/test_grafo.cpp src/grafo.cpp
	$(CXX) $(CXXFLAGS) -Isrc -o $@ $^

test_bfs: tests/test_bfs.cpp src/grafo.cpp src/bfs.cpp
	$(CXX) $(CXXFLAGS) -Isrc -o $@ $^

test_dfs: tests/test_dfs.cpp src/grafo.cpp src/dfs.cpp
	$(CXX) $(CXXFLAGS) -Isrc -o $@ $^

clean:
	rm -rf $(BUILD) redsocial test_grafo test_bfs test_dfs t[1-6].txt