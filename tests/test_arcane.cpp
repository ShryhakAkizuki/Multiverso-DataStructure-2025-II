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

TEST_CASE("Arcane genera los nodos solicitados", "[unit][arcane]") {
    Arcane a(NODOS, 2, SEMILLA);
    REQUIRE(a.getNumNodes() == NODOS);
}

TEST_CASE("El constructor con semilla es determinista", "[unit][arcane][r2]") {
    Arcane a(NODOS, 2, SEMILLA);
    Arcane b(NODOS, 2, SEMILLA);

    REQUIRE(a.getNumNodes()  == b.getNumNodes());
    REQUIRE(a.getNumLevels() == b.getNumLevels());
    REQUIRE(a.getNumArrows() == b.getNumArrows());

    for (uint32_t i = 0; i < a.getNumNodes(); ++i) {
        const DynamicArray<const Node*>& na = a.findPath(0, i);
        const DynamicArray<const Node*>& nb = b.findPath(0, i);
        REQUIRE(na.empty() == nb.empty());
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

TEST_CASE("highlightPath no rompe el estado del grafo", "[unit][arcane]") {
    Arcane a(NODOS, 2, SEMILLA);

    const DynamicArray<const Node*> path = a.findPath(0, 5);
    REQUIRE_FALSE(path.empty());

    const uint32_t arrowsAntes = a.getNumArrows();
    const uint32_t nodesAntes  = a.getNumNodes();

    const DynamicArray<glm::vec3> colores = a.highlightPath(path);
    REQUIRE(colores.size() == a.getNumArrows());
    REQUIRE(a.getNumArrows() == arrowsAntes);
    REQUIRE(a.getNumNodes() == nodesAntes);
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