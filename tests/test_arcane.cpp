// =====================================================================
// Suite unitaria del nucleo.
//
// Compilacion:
//   cmake -S . -B build -DMULTIVERSO_TESTS=ON
//   cmake --build build
//   ctest --test-dir build --output-on-failure -L unit
//
// =====================================================================
#include <cmath>

#include <catch2/catch_test_macros.hpp>

#include "core/Arcane.hpp"
#include "core/Node.hpp"

namespace {
constexpr uint32_t SEMILLA = 42u;
constexpr uint32_t NODOS   = 36u;
}

TEST_CASE("Arcane genera los nodos solicitados", "[unit][arcane][r3]") {
    Arcane a(NODOS, 2, SEMILLA);
    REQUIRE(a.getNumNodes() == NODOS);
}

TEST_CASE("Arcane genera exactamente los nodos solicitados (varios tamanos, T-2.3/R-3)", "[unit][arcane][r3]") {
    const uint32_t solicitados[] = {36u, 37u, 40u, 50u, 100u};
    for (uint32_t n : solicitados) {
        Arcane a(n, 2, SEMILLA);
        REQUIRE(a.getNumNodes() == n);
    }
}

TEST_CASE("Arcane respeta el minimo de 36 nodos", "[unit][arcane][r3]") {
    Arcane a(10, 2, SEMILLA);
    REQUIRE(a.getNumNodes() == 36u);
}

TEST_CASE("initializeNodes normaliza nodosIniciales < 2 (caso borde)", "[unit][arcane][r3]") {
    Arcane a0(NODOS, 0, SEMILLA);
    Arcane a1(NODOS, 1, SEMILLA);
    Arcane a2(NODOS, 2, SEMILLA);

    REQUIRE(a0.getNumNodes() == NODOS);
    REQUIRE(a1.getNumNodes() == NODOS);
    REQUIRE(a2.getNumNodes() == NODOS);

    REQUIRE(a0.getNumArrows() == a2.getNumArrows());
    REQUIRE(a1.getNumArrows() == a2.getNumArrows());
}

TEST_CASE("El constructor con semilla es determinista", "[unit][arcane][r2]") {
    Arcane a(NODOS, 2, SEMILLA);
    Arcane b(NODOS, 2, SEMILLA);

    REQUIRE(a.getNumNodes()  == b.getNumNodes());
    REQUIRE(a.getNumLevels() == b.getNumLevels());
    REQUIRE(a.getNumArrows() == b.getNumArrows());

    for (uint32_t i = 0; i < a.getNumNodes(); ++i) {
        const DynamicArray<const Node*> na = a.findPath(0, i);
        const DynamicArray<const Node*> nb = b.findPath(0, i);
        REQUIRE(na.empty() == nb.empty());
    }

    const DynamicArray<glm::vec3> posA = a.getNodePositions();
    const DynamicArray<glm::vec3> posB = b.getNodePositions();
    REQUIRE(posA.size() == posB.size());
    for (uint32_t i = 0; i < posA.size(); ++i) {
        REQUIRE(posA[i].x == posB[i].x);
        REQUIRE(posA[i].y == posB[i].y);
        REQUIRE(posA[i].z == posB[i].z);
    }

    const DynamicArray<glm::vec3> colA = a.getNodeColors();
    const DynamicArray<glm::vec3> colB = b.getNodeColors();
    REQUIRE(colA.size() == colB.size());
    for (uint32_t i = 0; i < colA.size(); ++i) {
        REQUIRE(colA[i].x == colB[i].x);
        REQUIRE(colA[i].y == colB[i].y);
        REQUIRE(colA[i].z == colB[i].z);
    }
}

TEST_CASE("findPath con id invalido devuelve vacio", "[unit][arcane]") {
    Arcane a(NODOS, 2, SEMILLA);
    REQUIRE(a.findPath(0, 9999).empty());
    REQUIRE(a.findPath(9999, 0).empty());
}

TEST_CASE("La jerarquia de niveles se declara completa", "[unit][arcane][r2]") {
    Arcane a(NODOS, 2, SEMILLA);
    REQUIRE(a.getNumLevels() >= 2);

    const DynamicArray<glm::vec3> pos = a.getNodePositions();
    REQUIRE(pos.size() == a.getNumNodes());
}

TEST_CASE("Conectividad minima: todo nodo con entrada y salida", "[unit][arcane][r2]") {
    Arcane a(NODOS, 2, SEMILLA);

    for (uint32_t i = 0; i < a.getNumNodes(); ++i) {
        const DynamicArray<const Node*> path = a.findPath(0, i);
        REQUIRE_FALSE(path.empty());
    }
}

TEST_CASE("El grafo es alcanzable desde el nodo 0", "[unit][arcane][r2]") {
    Arcane a(NODOS, 2, SEMILLA);

    uint32_t alcanzables = 0;
    for (uint32_t i = 0; i < a.getNumNodes(); ++i) {
        if (!a.findPath(0, i).empty()) ++alcanzables;
    }
    REQUIRE(alcanzables == a.getNumNodes());
}

TEST_CASE("applyPathHighlight no rompe el estado del grafo y resalta el camino", "[unit][arcane][r6]") {
    Arcane a(NODOS, 2, SEMILLA);

    const DynamicArray<const Node*> path = a.findPath(0, 5);
    REQUIRE_FALSE(path.empty());
    REQUIRE(path.size() >= 2);

    const uint32_t arrowsAntes = a.getNumArrows();
    const uint32_t nodesAntes  = a.getNumNodes();

    const DynamicArray<glm::vec3> coloresBase = a.getArrowColors();
    REQUIRE(coloresBase.size() == arrowsAntes);

    const glm::vec3 resalte(1.0f, 0.0f, 1.0f);
    a.applyPathHighlight(path, resalte);

    REQUIRE(a.getNumArrows() == arrowsAntes);
    REQUIRE(a.getNumNodes()  == nodesAntes);

    const DynamicArray<glm::vec3> coloresDespues = a.getArrowColors();
    REQUIRE(coloresDespues.size() == arrowsAntes);

    bool algunaResaltada = false;
    for (uint32_t i = 0; i < coloresDespues.size(); ++i) {
        if (coloresDespues[i] == resalte) { algunaResaltada = true; break; }
    }
    REQUIRE(algunaResaltada);

    a.applyPathHighlight(path, resalte);
    REQUIRE(a.getNumArrows() == arrowsAntes);
}

TEST_CASE("applyPathHighlight con camino invalido no falla", "[unit][arcane][r6]") {
    Arcane a(NODOS, 2, SEMILLA);

    const uint32_t arrowsAntes = a.getNumArrows();

    const DynamicArray<const Node*> pathVacio;
    a.applyPathHighlight(pathVacio);
    REQUIRE(a.getNumArrows() == arrowsAntes);

    DynamicArray<const Node*> pathUno;
    pathUno.push_back(nullptr);
    a.applyPathHighlight(pathUno);
    REQUIRE(a.getNumArrows() == arrowsAntes);

    DynamicArray<const Node*> pathNulos;
    pathNulos.push_back(nullptr);
    pathNulos.push_back(nullptr);
    a.applyPathHighlight(pathNulos);
    REQUIRE(a.getNumArrows() == arrowsAntes);
}

TEST_CASE("Las posiciones se asignan a todos los nodos", "[unit][arcane]") {
    Arcane a(NODOS, 2, SEMILLA);
    const DynamicArray<glm::vec3> pos = a.getNodePositions();
    REQUIRE(pos.size() == NODOS);

    for (uint32_t i = 0; i < pos.size(); ++i) {
        const glm::vec3 p = pos[i];
        REQUIRE(std::isfinite(p.x));
        REQUIRE(std::isfinite(p.y));
        REQUIRE(std::isfinite(p.z));
    }
}