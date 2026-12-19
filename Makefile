CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic
BUILD    := build
DATOS    := data/facebook_combined.txt

SRC := src/grafo.cpp src/bfs.cpp src/dfs.cpp
OBJ := $(SRC:src/%.cpp=$(BUILD)/%.o)

.PHONY: all test descargar experimentos clean

all: redsocial

redsocial: $(OBJ) $(BUILD)/main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD)/%.o: src/%.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: $(OBJ)
	$(CXX) $(CXXFLAGS) -Isrc -o $(BUILD)/test_grafo tests/test_grafo.cpp $(OBJ)
	./$(BUILD)/test_grafo

descargar:
	python3 scripts/descargar_datos.py

# Regenera todos los CSV de results/ (pendiente de definir los parametros finales)
experimentos: redsocial
	./redsocial distancias $(DATOS)
	./redsocial robustez $(DATOS)

clean:
	rm -rf $(BUILD) redsocial
